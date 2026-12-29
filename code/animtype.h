/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2025 Electronic Arts Inc.
 * Copyright 2026 OpenTS contributors
 *
 * Contains material derived from Electronic Arts source code.
 * Modified by OpenTS contributors, 2026.
 * EA's GPLv3 Section 7 additional terms and supplemental warranty
 * disclaimers apply; see LICENSE.md.
 ******************************************************************************/

#pragma once

#include "objtype.h"

#include "anim.hh"

class WarheadTypeClass;
class OverlayTypeClass;
class ShapeSet;
struct AnimSequence;

/****************************************************************************
**	All the animation objects are controlled by this class. It holds the static
**	data associated with each animation type.
*/
class AnimTypeClass : public ObjectTypeClass
{
		typedef ObjectTypeClass BASECLASS;

	public:

		/*
		**	This is the type number for this animation kind. It can be used as
		**	a unique identifier for animation types.
		*/
		AnimType HeapID;

		/*
		**	This is the frame that the animation is biggest. The biggest frame of animation
		**	will hide any changes to underlying ground (e.g., craters) that the animation
		**	causes, so these effects are delayed until this frame is reached. The end result
		**	is to prevent the player from seeing craters "pop" into existence.
		*/
		int Biggest;

		double Damage;

		/*
		**	Simple animation delay value between advancing of frames. This can
		**	be overridden by the control list.
		*/
		int Delay;

		/*
		**	The starting frame number for each animation sequence. Usually this is
		**	zero, but can sometimes be different if this animation is a sub sequence
		**	of a larger animation file.
		*/
		int Start;

		/*
		**	Looping animations might start at a different frame than the initial one.
		**	This is true for smoke effects that have a startup sequence followed by a
		**	continuous looping sequence.
		*/
		int LoopStart;

		/*
		**	For looping animations, this is the frame that will end all the middle loops
		**	of the animation. The last loop of the animation will proceed until the Stages
		**	has been fully completed.
		*/
		int LoopEnd;

		/*
		**	The number of stages that this animation sequence will progress through
		**	before it loops or ends.
		*/
		int Stages;

		/*
		**	This is the normal loop count for this animation. Usually this is one, but
		**	for some animations, it may be larger.
		*/
		int Loops;

		/*
		**	This is the sound effect to play when this animation starts. Usually, this
		**	applies to explosion animations.
		*/
		VocType Sound;

		/*
		**	If the animation is to launch into another animation, then
		**	the secondary animation will be defined here.
		*/
		AnimTypeClass const * ChainTo;

		int DetailLevel;

		int TranslucencyDetailLevel;

		// Game frames to wait before the next loop.
		int RandomLoopDelayMin;
		int RandomLoopDelayMax;

		// In game frames per frame. Replaces Delay unless both are 0.
		int RandomRateMin;
		int RandomRateMax;

		// 0, 25, 50 or 75.
		int Translucency;

		AnimTypeClass const * Spawns;

		// Between 0 and twice this many are created.
		int SpawnCount;

		// Unused.
		VocType StartSound;

		VocType BounceSound;

		VocType ExpireSound;

		AnimTypeClass const * BounceAnim;

		// Without it, a bouncing animation does no damage when it comes to rest.
		AnimTypeClass const * ExpireAnim;

		AnimTypeClass const * TrailerAnim;

		// In game frames.
		int TrailerSeperation;

		double Elasticity;

		// A meteor always starts at this speed.
		double MinZVel;

		// Always 3.5. There is no key for it.
		double MaxZVel;

		double MaxXYVel;

		WarheadTypeClass const * Warhead;

		// In leptons.
		int DamageRadius;

		// Each cell gets this overlay or one of the three after it.
		OverlayTypeClass const * TiberiumSpawnType;

		// In cells.
		int TiberiumSpreadRadius;

		// In leptons, added to Sort_Y.
		int YSortAdjust;

		// In pixels.
		int YDrawOffset;

		// Frames for each of the 8 directions of a burning infantryman.
		int RunningFrames;

		// A burning infantryman who runs to the nearest water.
		bool IsFlamingGuy;

		bool IsVeins;

		bool IsMeteor;

		bool IsTiberiumChainReaction;

		bool IsTiberium;

		bool IsBouncer;

		// Repeats the picture up to the top of the screen.
		bool IsTiled;

		// On a building, the animation gets the colors of the player.
		bool IsShouldUseCellDrawer;

		bool IsUseNormalLight;

		// Loaded with CCFileClass instead of MFCD. Free ImageData with Free_Uncached_Shape.
		bool IsDemandLoad;

		bool IsAnimatedTiberium;

		bool IsAltPalette;

		/*
		**	If this animation should run at a constant apparent rate regardless
		**	of game speed setting, then this flag will be set to true.
		*/
		bool IsNormalized;

		/*
		**	If this animation should be rendered and sorted with the other ground
		**	units, then this flag is true. Typical of this would be fire and other
		**	low altitude animation effects.
		*/
		bool IsGroundLayer;

		bool IsFlat;

		/*
		**	If this animation should be rendered in a translucent fashion, this flag
		**	will be true. Translucent colors are some of the reds and some of the
		**	grays. Typically, smoke and some fire effects have this flag set.
		*/
		bool IsTranslucent;

		/*
		**	Some animations leave a scorch mark behind. Napalm and other flame
		**	type explosions are typical of this type.
		*/
		bool IsScorcher;

		/*
		**	If this is the special flame thrower animation, then custom affects
		**	occur as it is playing. Specifically, scorch marks and little fire
		**	pieces appear as the flame jets forth.
		*/
		bool IsFlameThrower;

		/*
		**	Some explosions are of such violence that they leave craters behind.
		**	This flag will be true for those types.
		*/
		bool IsCraterForming;

		/*
		**	If this animation should attach itself to any unit that is in the same
		**	location as itself, then this flag will be true. Most vehicle impact
		**	explosions are of this type.
		*/
		bool IsSticky;

		bool IsPingPong;

		bool IsReverse;

		bool IsShouldFogRemove;

		//---------------------------------------------------------------------------
		AnimTypeClass(char const * ininame = NULL);
		virtual ~AnimTypeClass(void) override;

		virtual ClassID Class_ID(void) const override;

		virtual void Serialize(SaveStreamClass & stream) override;
		virtual void Post_Load(void) override;

		static void Init(TheaterType theater);
		static char const * Name_From(AnimType anim);
		static AnimType From_Name(char const * name);
		static AnimTypeClass * Find_Or_Make(char const * name);

		/*
		**	Query functions.
		*/
		virtual RTTIType Fetch_RTTI(void) const override {return(RTTI_ANIMTYPE);}
		virtual void Compute_CRC(CRCEngine &) const override;
		virtual int Fetch_Heap_ID(void) const override {return(HeapID);}
		virtual void Detach(AbstractClass const * target, bool all = true) override;

		virtual void Init_Theater(TheaterType theater) override;
		virtual bool Read_INI(CCINIClass const & ini) override;

		virtual bool Create_And_Place(Cell const &, HouseClass * house = NULL) const override {return(false);};
		virtual ObjectClass * Create_One_Of(HouseClass *) const override {return(NULL);};

		virtual void Load_Image(TheaterType theater);

		AnimSequence Sequence(void) const;

	private:
		void Uncached_Image_Name(char * fullname, TheaterType theater) const;
		void const * Find_Image(TheaterType theater) const;
		void Load_Uncached_Image(TheaterType theater);
		void Measure_Image(ShapeSet const * shape);
};
