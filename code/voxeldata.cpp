/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#include "always.h"

#include "_voxel.h"

#include "wwfile.h"

#include <memory>


VoxelDataStruct::~VoxelDataStruct(void)
{
	Clear();
}


/// <summary>
/// Frees the model and its motion data, leaving both pointers NULL.
/// </summary>
void VoxelDataStruct::Clear(void)
{
	delete VoxLib;
	VoxLib = NULL;
	delete MotLib;
	MotLib = NULL;
}


/// <summary>
/// Replaces what this holds with a model and the motion data that places its layers.
/// Afterward both libraries are ready to draw with, or neither is held.
/// </summary>
/// <returns>bool; Were both files present and read in full?</returns>
bool VoxelDataStruct::Load(FileClass & vxl, FileClass & hva)
{
	Clear();

	if (!vxl.Is_Available()) {
		return(false);
	}

	auto voxlib = std::make_unique<VoxelLibrary>(vxl);
	auto motlib = std::make_unique<MotionLibrary>(hva);
	if (voxlib->Load_Failed() || motlib->Load_Failed()) {
		return(false);
	}

	motlib->Scale(voxlib->Get_Layer_Info(0, 0).Scale);

	VoxLib = voxlib.release();
	MotLib = motlib.release();
	return(true);
}
