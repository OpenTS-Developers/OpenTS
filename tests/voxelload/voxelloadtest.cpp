/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

// Tests that a voxel model loads only as a complete pair, that one part failing leaves the others
// alone, and which body model a vehicle is drawn with.
//
// Needs no game data.

#include "always.h"

#include "_voxel.h"
#include "bodymodel.h"
#include "ramfile.h"
#include "voxdrsys.h"
#include "voxel.hh"

#include "doctest/doctest.h"

#include <cstring>
#include <vector>

// Standing in for voxdrsys.cpp and the palette library, which the harness does not build.
extern "C" {
unsigned char VoxelDrawBuffer[262144];
unsigned char VoxelDrawZBuffer[262144];
unsigned char VoxelPaletteTranslateTable[MAX_PALETTE_LOOKUP_ENTRIES][VOXEL_PALETTE_SIZE];
}

RGBStruct VoxelRGBColors[VOXEL_PALETTE_SIZE];

namespace VoxelDrawSystem {
	BOOL EnableLighting = 0;
	BOOL EnableZBuffer = 0;
}

VoxelPaletteLibrary::VoxelPaletteLibrary(RGBStruct *, void *) {}
VoxelPaletteLibrary::~VoxelPaletteLibrary(void) {}
void VoxelPaletteLibrary::Calculate_Lookup_Table(float *, int) {}

namespace {

using Bytes = std::vector<char>;

constexpr float SCALE = 0.5f;
constexpr int LEVEL = 104;


template<class T>
void Append(Bytes & bytes, T const & value)
{
	char const * raw = reinterpret_cast<char const *>(&value);
	bytes.insert(bytes.end(), raw, raw + sizeof(value));
}


// A model with one layer and no voxels.
Bytes Make_VXL(unsigned char xsize)
{
	Bytes bytes;

	VoxelHeaderStruct header = {};
	header.LayerCount = 1;
	header.LayerInfoCount = 1;
	header.DataSize = 4;
	Append(bytes, header);

	Append(bytes, VoxelLayerHeaderStruct{});
	Append(bytes, int(0));

	VoxelLayerInfoStruct info = {};
	info.Scale = SCALE;
	info.XSize = xsize;
	info.YSize = 1;
	info.ZSize = 1;
	Append(bytes, info);
	return(bytes);
}


// Motion data with one layer and one frame, which moves the layer by 8 along X.
Bytes Make_HVA(void)
{
	Bytes bytes;

	VoxelAnimFileHeaderStruct header = {};
	header.FrameCount = 1;
	header.LayerCount = 1;
	Append(bytes, header);

	char const name[MAX_VOXEL_NAME_LENGTH] = {};
	Append(bytes, name);

	float const matrix[12] = {1, 0, 0, 8,  0, 1, 0, 0,  0, 0, 1, 0};
	Append(bytes, matrix);
	return(bytes);
}


// A file held in memory, or one that does not exist when it is given no bytes.
class ModelFile : public RAMFileClass
{
	public:
		ModelFile(Bytes & bytes) : RAMFileClass(bytes.data(), (int)bytes.size()), IsPresent(!bytes.empty()) {}

		virtual bool Is_Available(int = false) override {return(IsPresent);}
		virtual int Open(char const *, int access = READ) override {return(Open(access));}
		virtual int Open(int access = READ) override {return(IsPresent && RAMFileClass::Open(access));}

	private:
		bool IsPresent;
};


bool Load(VoxelDataStruct & part, Bytes vxl, Bytes hva)
{
	ModelFile vxlfile(vxl);
	ModelFile hvafile(hva);
	return(part.Load(vxlfile, hvafile));
}


Bytes Truncated(Bytes bytes)
{
	bytes.resize(bytes.size() - 8);
	return(bytes);
}


bool Is_Empty(VoxelDataStruct const & part)
{
	return(part.VoxLib == nullptr && part.MotLib == nullptr);
}

}


TEST_CASE("a complete pair loads and its motion takes the model's scale")
{
	VoxelDataStruct part;
	REQUIRE(Load(part, Make_VXL(20), Make_HVA()));
	REQUIRE(part.VoxLib != nullptr);
	REQUIRE(part.MotLib != nullptr);
	CHECK(part.VoxLib->Get_Layer_Info(0, 0).XSize == 20);
	CHECK(part.MotLib->Get_Frame_Count() == 1);
	CHECK(part.MotLib->Get_Layer_Matrix(0, 0).Get_X_Translation() == 8 * SCALE);
}


TEST_CASE("a pair with a missing or incomplete file loads nothing")
{
	VoxelDataStruct part;

	CHECK_FALSE(Load(part, {}, {}));
	CHECK(Is_Empty(part));

	CHECK_FALSE(Load(part, {}, Make_HVA()));
	CHECK(Is_Empty(part));

	CHECK_FALSE(Load(part, Make_VXL(20), {}));
	CHECK(Is_Empty(part));

	CHECK_FALSE(Load(part, Truncated(Make_VXL(20)), Make_HVA()));
	CHECK(Is_Empty(part));

	CHECK_FALSE(Load(part, Make_VXL(20), Truncated(Make_HVA())));
	CHECK(Is_Empty(part));
}


TEST_CASE("a failed turret or barrel leaves the body loaded")
{
	VoxelDataStruct body;
	VoxelDataStruct turret;
	VoxelDataStruct barrel;

	REQUIRE(Load(body, Make_VXL(20), Make_HVA()));
	CHECK_FALSE(Load(turret, Make_VXL(10), {}));
	CHECK_FALSE(Load(barrel, {}, {}));

	CHECK(Is_Empty(turret));
	CHECK(Is_Empty(barrel));
	REQUIRE(body.VoxLib != nullptr);
	REQUIRE(body.MotLib != nullptr);
	CHECK(body.VoxLib->Get_Layer_Info(0, 0).XSize == 20);
}


TEST_CASE("loading again replaces the model, and a failure drops the old one")
{
	VoxelDataStruct part;
	REQUIRE(Load(part, Make_VXL(20), Make_HVA()));
	REQUIRE(Load(part, Make_VXL(30), Make_HVA()));
	CHECK(part.VoxLib->Get_Layer_Info(0, 0).XSize == 30);

	CHECK_FALSE(Load(part, {}, {}));
	CHECK(Is_Empty(part));
}


TEST_CASE("the water model shows only on water, off a bridge, and below one level")
{
	CHECK(Is_On_Water_Surface(LAND_WATER, false, 0, LEVEL));
	CHECK(Is_On_Water_Surface(LAND_WATER, false, LEVEL - 1, LEVEL));

	CHECK_FALSE(Is_On_Water_Surface(LAND_WATER, false, LEVEL, LEVEL));
	CHECK_FALSE(Is_On_Water_Surface(LAND_WATER, true, 0, LEVEL));
	CHECK_FALSE(Is_On_Water_Surface(LAND_BEACH, false, 0, LEVEL));
	CHECK_FALSE(Is_On_Water_Surface(LAND_CLEAR, false, 0, LEVEL));
	CHECK_FALSE(Is_On_Water_Surface(LAND_ICE, false, 0, LEVEL));
}


TEST_CASE("the water model shows on water and hides the empty spawner's model")
{
	CHECK(Choose_Body_Model(true, true, false, false) == BODY_MODEL_WATER);
	CHECK(Choose_Body_Model(true, true, true, true) == BODY_MODEL_WATER);
	CHECK(Choose_Body_Model(true, false, false, false) == BODY_MODEL_NORMAL);
}


TEST_CASE("the empty spawner's model shows only while no aircraft are aboard")
{
	CHECK(Choose_Body_Model(false, false, true, true) == BODY_MODEL_NO_SPAWN);
	CHECK(Choose_Body_Model(true, false, true, true) == BODY_MODEL_NO_SPAWN);
	CHECK(Choose_Body_Model(true, false, true, false) == BODY_MODEL_NORMAL);
}


TEST_CASE("an alternate that did not load falls back to the next body that applies")
{
	CHECK(Choose_Body_Model(false, true, false, false) == BODY_MODEL_NORMAL);
	CHECK(Choose_Body_Model(false, true, true, true) == BODY_MODEL_NO_SPAWN);
	CHECK(Choose_Body_Model(false, true, false, true) == BODY_MODEL_NORMAL);
}
