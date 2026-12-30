/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "matrix3d.h"
#include "vector3.h"


#define VOXEL_ANIM_ID "Voxel Animation"

#define MAX_VOXEL_NAME_LENGTH 16 // Fixed by the file format; do not change.

#define VOXEL_PALETTE_SIZE 256

enum VoxelBoundsEnum {
	VOXEL_BOUNDS_BFR = 0, // Bottom Front Right (+X +Y -Z)
	VOXEL_BOUNDS_BBR = 1, // Bottom Back  Right (+X -Y -Z)
	VOXEL_BOUNDS_BBL = 2, // Bottom Back  Left  (-X -Y -Z)
	VOXEL_BOUNDS_BFL = 3, // Bottom Front Left  (-X +Y -Z)
	VOXEL_BOUNDS_TFR = 4, // Top    Front Right (+X +Y +Z)
	VOXEL_BOUNDS_TBR = 5, // Top    Back  Right (+X -Y +Z)
	VOXEL_BOUNDS_TBL = 6, // Top    Back  Left  (-X -Y +Z)
	VOXEL_BOUNDS_TFL = 7, // Top    Front Left  (-X +Y +Z)
	VOXEL_BOUNDS_COUNT
};

#define MAX_PALETTE_LOOKUP_ENTRIES 32

#define VOXEL_PALETTE_LOOKUP_NEUTRAL (MAX_PALETTE_LOOKUP_ENTRIES / 2)

struct VoxelHeaderStruct
{
	char Name[MAX_VOXEL_NAME_LENGTH];

	unsigned int PaletteCount;

	int LayerCount;

	int LayerInfoCount;

	int DataSize;
};
static_assert(sizeof(VoxelHeaderStruct) == 32, "the VXL header before the remap bytes and palette is 32 bytes on disk");


struct VoxelLayerHeaderStruct
{
	char Name[MAX_VOXEL_NAME_LENGTH];

	int InfoIndex;

	int Unused1;
	unsigned char Unused2;
};
static_assert(sizeof(VoxelLayerHeaderStruct) == 28, "the VXL section header is 28 bytes on disk; the last byte is padded out to a word");


struct VoxelLayerInfoStruct
{
	int StartOffset;

	int EndOffset;

	int DataOffset;

	float Scale;

	float Transform[12];

	Vector3 MinBounds;
	Vector3 MaxBounds;

	unsigned char XSize;
	unsigned char YSize;
	unsigned char ZSize;

	unsigned char NormalType;
};
static_assert(sizeof(VoxelLayerInfoStruct) == 92, "the VXL section tailer is 92 bytes on disk");


struct VoxelAnimFileHeaderStruct
{
	char Name[MAX_VOXEL_NAME_LENGTH];

	int FrameCount;

	int LayerCount;
};
static_assert(sizeof(VoxelAnimFileHeaderStruct) == 24, "the HVA header is 24 bytes on disk");
