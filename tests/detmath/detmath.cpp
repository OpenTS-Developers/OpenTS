/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

// Holds every DetMath function to fixed result bits over the inputs the simulation gives it.
// The digests are the same in the Win32 and x64 builds; a difference means a match between
// the two builds would go out of sync. Needs no game data.

#include <bit>
#include <cstdint>
#include <cstring>
#include <limits>

#include "detmath.h"
#include "face.h"

#include "doctest/doctest.h"

namespace {

class Digest
{
	public:
		void Add(double value)
		{
			std::uint64_t bits;
			std::memcpy(&bits, &value, sizeof(bits));
			Hash = (Hash ^ bits) * 1099511628211ull;
		}

		void Add(float value)
		{
			std::uint32_t bits;
			std::memcpy(&bits, &value, sizeof(bits));
			Hash = (Hash ^ bits) * 1099511628211ull;
		}

		std::uint64_t Hash = 14695981039346656037ull;
};


template<typename T>
bool Same_Bits(T a, T b)
{
	return(std::memcmp(&a, &b, sizeof(T)) == 0);
}


TEST_CASE("sin and cos of every facing")
{
	Digest sines, cosines, tangents, float_sines, float_cosines;
	for (int facing = 0; facing < 65536; facing++) {
		double const radians = DirType(facing).As_Radian();
		sines.Add(DetMath::sin(radians));
		cosines.Add(DetMath::cos(radians));
		tangents.Add(DetMath::tan(radians));
		float_sines.Add(DetMath::sinf((float)radians));
		float_cosines.Add(DetMath::cosf((float)radians));
	}
	CHECK(sines.Hash == 0x2374041bbec07739ull);
	CHECK(cosines.Hash == 0x9b78f1a66b78b496ull);
	CHECK(tangents.Hash == 0xf28a776a080008a6ull);
	CHECK(float_sines.Hash == 0x8b473b5f109f3c40ull);
	CHECK(float_cosines.Hash == 0x51593e916ae6e619ull);
}


// Phases and rotations can grow past one turn, which takes the argument reductions musl
// uses for larger angles.
TEST_CASE("sin, cos and tan of large angles")
{
	Digest medium, huge;
	for (int step = -20000; step <= 20000; step++) {
		double const radians = step * 0.0371;
		medium.Add(DetMath::sin(radians));
		medium.Add(DetMath::cos(radians));
		medium.Add(DetMath::tan(radians));
		medium.Add(DetMath::tan((float)radians));
	}
	for (int step = 1; step <= 2000; step++) {
		double const radians = step * 7.0e15;
		huge.Add(DetMath::sin(radians));
		huge.Add(DetMath::cos(-radians));
		huge.Add(DetMath::tan(radians));
	}
	CHECK(medium.Hash == 0x514573d729b2a4a1ull);
	CHECK(huge.Hash == 0x7be726a8ee330211ull);
}


TEST_CASE("atan2 of coordinate deltas")
{
	Digest doubles, floats;
	for (int y = -300; y <= 300; y++) {
		for (int x = -300; x <= 300; x += 3) {
			doubles.Add(DetMath::atan2((double)y, (double)x));
			floats.Add(DetMath::atan2f((float)y, (float)x));
		}
	}
	CHECK(doubles.Hash == 0x5d42e88e1e44ae1bull);
	CHECK(floats.Hash == 0x595d74836d81a39full);
}


TEST_CASE("inverse functions, pow and log")
{
	Digest inverse, powers, logs;
	for (int step = -1000; step <= 1000; step++) {
		double const ratio = step / 1000.0;
		inverse.Add(DetMath::asin(ratio));
		inverse.Add(DetMath::acos(ratio));
		inverse.Add(DetMath::atan(ratio * 8.0));
		inverse.Add(DetMath::asin((float)ratio));
		inverse.Add(DetMath::acos((float)ratio));
		inverse.Add(DetMath::atan((float)(ratio * 8.0)));
	}
	for (int step = 1; step <= 4000; step++) {
		double const value = step / 16.0;
		powers.Add(DetMath::pow(value, 2.0));
		powers.Add(DetMath::pow(value / 128.0 - 1.0, 3.0));
		powers.Add(DetMath::pow(value, step / 997.0 - 2.0));
		powers.Add(DetMath::pow((float)value, 0.75f));
	}
	for (int step = -300; step <= 300; step++) {
		double const value = 1.37 * DetMath::pow(10.0, step);
		logs.Add(DetMath::log(value));
		logs.Add(DetMath::log((float)(step + 301)));
	}
	CHECK(inverse.Hash == 0x4582d183ea1f2d13ull);
	CHECK(powers.Hash == 0xb40c3e650e8d6175ull);
	CHECK(logs.Hash == 0x7dab39b8e90852f5ull);
}


TEST_CASE("every NaN result is the same quiet NaN")
{
	double const nan = std::numeric_limits<double>::quiet_NaN();
	double const payload_a = std::bit_cast<double>(0x7ff8000000000001ull);
	double const payload_b = std::bit_cast<double>(0xfff8000000000002ull);
	double const infinity = std::numeric_limits<double>::infinity();

	CHECK(Same_Bits(DetMath::atan2(payload_a, payload_b), nan));
	CHECK(Same_Bits(DetMath::pow(payload_a, payload_b), nan));
	CHECK(Same_Bits(DetMath::atan(payload_b), nan));
	CHECK(Same_Bits(DetMath::sin(infinity), nan));
	CHECK(Same_Bits(DetMath::asin(2.0), nan));
	CHECK(Same_Bits(DetMath::log(-1.0), nan));
	CHECK(Same_Bits(DetMath::atan2f((float)payload_a, (float)payload_b), std::numeric_limits<float>::quiet_NaN()));
}

}
