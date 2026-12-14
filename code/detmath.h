/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/


#pragma once

#include <concepts>
#include <limits>


// Engine code calls these instead of the <cmath> functions of the same name. They return the
// same bits on Win32 and x64, where the C runtimes round some sin, cos and atan2 results
// differently and a match between the two builds goes out of sync.
extern "C" {
	double musl_sin(double);
	double musl_cos(double);
	double musl_tan(double);
	double musl_asin(double);
	double musl_acos(double);
	double musl_atan(double);
	double musl_atan2(double, double);
	double musl_pow(double, double);
	double musl_log(double);
}


namespace DetMath
{
	// Every NaN result becomes the same quiet NaN, because the Win32 and x64 builds of musl
	// pick a different NaN when both arguments are NaN.
	inline double Fixed_NaN(double x) { return(x == x ? x : std::numeric_limits<double>::quiet_NaN()); }

	inline double sin(double x) { return(Fixed_NaN(musl_sin(x))); }
	inline double cos(double x) { return(Fixed_NaN(musl_cos(x))); }
	inline double tan(double x) { return(Fixed_NaN(musl_tan(x))); }
	inline double asin(double x) { return(Fixed_NaN(musl_asin(x))); }
	inline double acos(double x) { return(Fixed_NaN(musl_acos(x))); }
	inline double atan(double x) { return(Fixed_NaN(musl_atan(x))); }
	inline double atan2(double y, double x) { return(Fixed_NaN(musl_atan2(y, x))); }
	inline double pow(double x, double y) { return(Fixed_NaN(musl_pow(x, y))); }
	inline double log(double x) { return(Fixed_NaN(musl_log(x))); }

	// Float arguments pick these, as they pick the float overloads of <cmath>. They round the
	// double result, because musl's float functions gave different results on Win32 and x64.
	inline float sin(float x) { return(float(sin(double(x)))); }
	inline float cos(float x) { return(float(cos(double(x)))); }
	inline float tan(float x) { return(float(tan(double(x)))); }
	inline float asin(float x) { return(float(asin(double(x)))); }
	inline float acos(float x) { return(float(acos(double(x)))); }
	inline float atan(float x) { return(float(atan(double(x)))); }
	inline float atan2(float y, float x) { return(float(atan2(double(y), double(x)))); }
	inline float pow(float x, float y) { return(float(pow(double(x), double(y)))); }
	inline float log(float x) { return(float(log(double(x)))); }
	inline float sinf(float x) { return(sin(x)); }
	inline float cosf(float x) { return(cos(x)); }
	inline float atan2f(float y, float x) { return(atan2(y, x)); }

	// Integer arguments are taken as double, as <cmath> takes them.
	template<std::integral T> double sin(T x) { return(sin(double(x))); }
	template<std::integral T> double cos(T x) { return(cos(double(x))); }
	template<std::integral T> double tan(T x) { return(tan(double(x))); }
	template<std::integral T> double atan(T x) { return(atan(double(x))); }
	template<typename T, typename U> requires (!(std::same_as<T, double> && std::same_as<U, double>) && !(std::same_as<T, float> && std::same_as<U, float>))
	double atan2(T y, U x) { return(atan2(double(y), double(x))); }
	template<typename T, typename U> requires (!(std::same_as<T, double> && std::same_as<U, double>) && !(std::same_as<T, float> && std::same_as<U, float>))
	double pow(T x, U y) { return(pow(double(x), double(y))); }
	template<std::integral T> double log(T x) { return(log(double(x))); }
}
