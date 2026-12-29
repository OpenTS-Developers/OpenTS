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

/* $Header: /CounterStrike/ANIM.H 1     3/03/97 10:24a Joe_bostic $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : ANIM.H                                                       *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : May 30, 1994                                                 *
 *                                                                                             *
 *                  Last Update : May 30, 1994   [JLB]                                         *
 *                                                                                             *
 *---------------------------------------------------------------------------------------------*
 * Functions:                                                                                  *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#pragma once

#include "animstage.h"
#include "animtype.h"
#include "bounce.h"
#include "coord.h"
#include "object.h"
#include "stage.h"
#include "sun.h"

#include "draw.hh"
#include "layer.hh"

#include <vector>

class ConvertClass;
class CRCEngine;


struct AnimDrawContext
{
	AnimTypeClass const * Class = nullptr;
	int Stage = 0;
	int StageCount = 0;
	Coord RenderCoord;
	int Height = 0;
	int HeightAGL = 0;
	bool IsBouncing = false;
	bool IsAttachedToCell = false;
	bool IsFalling = false;
};


struct AnimDrawClass
{
	ShapeFlags_Type ShapeFlags = ShapeFlags_Type(SHAPE_WIN_REL|SHAPE_CENTER);

	int ZAdjust = 0;

	// 0 to 15. Above that, nothing is drawn.
	char TranslucencyLevel = 0;

	ConvertClass * AlternativeDrawer = nullptr;

	unsigned AlternativeBrightness = NORMAL_LIGHT;

	/*
	**	If this animation is invisible, then this flag will be true. An invisible
	**	animation is one that is created for the sole purpose of keeping all
	**	machines synchronized. It will not be displayed.
	*/
	bool IsInvisible = false;

	bool IsFogged = false;

	void Draw(AnimDrawContext const & context, Point2D const & point, Rect const & cliprect) const;

	void Compute_CRC(CRCEngine & crc) const;

	template<typename S>
	void Serialize(S & stream)
	{
		stream.Serialize(ShapeFlags);
		stream.Serialize(ZAdjust);
		stream.Serialize(TranslucencyLevel);
		stream.Serialize(AlternativeBrightness);
		stream.Serialize(IsInvisible);
		stream.Serialize(IsFogged);
	}
};


/**********************************************************************************************
**	This is the class that controls the shape animation objects. Shape animation objects are
**	displayed over the top of the game map. Typically, they are used for explosion and fire
**	effects.
*/
class AnimClass : public ObjectClass
{
		typedef ObjectClass BASECLASS;

	public:

		/*
		**	This points to the type of animation object this is.
		*/
		AnimTypeClass * Class;

		AnimStageClass Stage;
		AnimDrawClass Draw;

		AnimClass(AnimTypeClass const * type, Coord const & coord, int timedelay=0, int loop=1, ShapeFlags_Type flags=ShapeFlags_Type(SHAPE_WIN_REL|SHAPE_CENTER), int zadjust = 0);
		AnimClass(void);
		virtual ~AnimClass(void) override;

		virtual ClassID Class_ID(void) const override;

		virtual void Serialize(SaveStreamClass & stream) override;
		virtual void Post_Load(void) override;

		/*---------------------------------------------------------------------
		**	Member function prototypes.
		*/
		static void Post_Load_Game(void);

		void Attach_To(ObjectClass *obj);
		static void Do_Atom_Damage(HousesType ownerhouse, Cell const & cell);

		virtual RTTIType Fetch_RTTI(void) const override;
		virtual void Compute_CRC(CRCEngine &) const override;
		virtual bool Limbo(void) override;
		virtual void Delete_Me(void) override;
		virtual int Get_Height(void) const override;

		virtual bool Mark(MarkType mark=MARK_CHANGE) override;
		virtual bool Render(Rect & rect, bool forced, bool extras_only = false) const override;
		virtual Coord Center_Coord(void) const override;
		virtual int Sort_Y(void) const override;
		virtual LayerType In_Which_Layer(void) const override;
		virtual ObjectTypeClass const * Class_Of(void) const override;
		virtual Cell const * Occupy_List(bool = false) const override;
		virtual void Draw_It(Point2D const & point, Rect const & cliprect) const override;
		virtual void AI(void) override;
		virtual void Detach(AbstractClass const * target, bool all) override;

		void Attach_To_Cell(int zadjust)
		{
			IsAttachedToCell = true;
			Draw.ZAdjust = zadjust;
			IsToDeleteOnOverpass = true;
		}

		void Disable(void);
		void Enable(void);

		void Vein_Attack_AI(void);
		void Flaming_Guy_AI(void);

		Coord Next_Flaming_Guy_Coord(void);
		bool Is_Valid_Flaming_Guy_Cell(Cell const & cell);

		virtual BounceResultType Bounce_AI(void);
		virtual int Stage_Count(void) const;

		int Fetch_Stage(void) const {return(Stage.Playback.Fetch_Stage());}
		void Set_Stage(int stage) {Stage.Playback.Set_Stage(stage);}
		void Set_Rate(int rate) {Stage.Playback.Set_Rate(rate);}
		void Set_Step(int step) {Stage.Playback.Set_Step(step);}

		/*
		**	If this animation is attached to an object, then this points to that object. An
		**	animation that is attached will follow that object as it moves. This is important
		**	for animations such as flames and smoke.
		*/
		// While this is set, the coordinate of the animation is an offset from the center of the
		// object.
		ObjectClass * xObject;

		/*
		**	If this animation has an owner, then it will be recorded here. An owner
		**	is used when damage is caused by this animation during the middle of its
		**	animation.
		*/
		HousesType OwnerHouse;

		// In leptons, added to Sort_Y.
		int YSortAdjust;

		// The next cell to which a burning infantryman runs.
		Coord FlamingGuyCoords;

		int FlamingGuyRetries;

		bool IsBuildingAnim;

		BounceClass Bounce;

		/*
		**	If this is an animation that damages whatever it is attached to, then this
		**	value holds the accumulation of fractional damage points. When the accumulated
		**	fractions reach 256, then one damage point is applied to the attached object.
		*/
		double Accum;

		bool IsBouncing;

	protected:
		void Middle(void);
		void Start(void);

	public:
		bool IsAttachedToCell;

		bool IsToDeleteOnOverpass;

		// No sound and no damage.
		bool IsInert;

		bool IsFlamingGuyEnd;

	private:
		/*
		**	Delete this animation at the next opportunity. This is flagged when the
		**	animation is to be prematurely ended as a result of some outside event.
		*/
		bool IsToDelete;

		bool IsDisabled;
};


class MoveFlashClass
{
	public:
		static void Create(Coord const & coord);
		static bool AI_All(void);
		static void Clear_All(void);

		static std::vector<MoveFlashClass> const & All(void) {return(MoveFlashes);}

		LayerType In_Which_Layer(void) const;
		bool Is_Delayed(void) const {return(Stage.Delay != 0);}
		Coord const & Center_Coord(void) const {return(Position);}
		AnimTypeClass const * Class_Of(void) const {return(Class);}
		void Draw_It(Point2D const & point, Rect const & cliprect) const;

	private:
		MoveFlashClass(AnimTypeClass const * type, Coord const & coord);

		bool AI(void);
		void Start(void) const;

		AnimTypeClass const * Class;
		Coord Position;
		AnimStageClass Stage;
		AnimDrawClass Draw;

		static std::vector<MoveFlashClass> MoveFlashes;
};


void Shorten_Attached_Anims(ObjectClass * obj);
