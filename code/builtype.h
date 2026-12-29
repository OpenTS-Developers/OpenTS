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

#include "face.h"
#include "techtype.h"

#include "banim.hh"
#include "bsize.hh"
#include "bstate.hh"
#include "struct.hh"
#include "super.hh"

#include <cstdint>
#include <optional>

class OverlayTypeClass;
class IsometricTileTypeClass;
class BSurface;
class ShapeSet;

/***************************************************************************
**	Building types need some special information custom to buildings. This
**	is a derived class that elaborates these additional data elements.
*/
class BuildingTypeClass : public TechnoTypeClass
{
		typedef TechnoTypeClass BASECLASS;
	public:

		/*
		**	This is the structure type identifier. It can serve as a unique
		**	identification number for building types.
		*/
		StructType HeapID;

		/*
		**	This is a pointer to a list of offsets (from the upper left corner) that
		**	are used to indicate the building's "footprint". This footprint is used
		**	to determine building placement legality and terrain passibility.
		*/
		Cell const * OccupyList;

		/*
		**	The construction animation graphic data pointer is
		**	pointed to by this element.
		*/
		void const * BuildupData;

		// Unused.
		Point3D HalfDamageSmokeLocation1;
		Point3D HalfDamageSmokeLocation2;

		VocType GateUpSound;

		VocType GateDownSound;

		// In minutes.
		double GateCloseDelay;

		// Radius of the light in leptons.
		int LightVisibility;

		// 1000 times the value in the INI file. This applies to the tints below, too.
		int LightIntensity;

		int LightRedTint;
		int LightGreenTint;
		int LightBlueTint;

		// 0xFFFF,0xFFFF if not set. Only the primary one is used.
		Point2D PrimaryFirePixelOffset;
		Point2D SecondaryFirePixelOffset;

		OverlayTypeClass const * ToOverlay;

		IsometricTileTypeClass const * ToTile;

		TStringID<15> BuildupFilename;

		TStringID<23> PowersUpBuilding;

		TechnoTypeClass const * FreeUnit;

		/*
		**	This is the direction (from the center cell) of the building in order to find a
		**	legitimate foundation square. This location will be used for targeting and capture
		**	move destination purposes.
		*/
		FacingType FoundationFace;

		/*
		**	Adjacent distance for building next to.
		*/
		int Adjacent;

		/*
		**	This flag specifies the type of object this factory building can "produce". For non
		**	factory buildings, this value will be RTTI_NONE.
		*/
		RTTIType ToBuild;

		bool IsNaval;

		// One bit per ProdCategoryType. If empty, Served_Categories uses the default for ToBuild.
		std::optional<std::uint16_t> FactoryCategories;

		bool IsAIParallelProduction;

		/*
		**	For building that produce ground units (infantry and vehicles), there is a default
		**	exit point defined. This point is where the object is first placed on the map.
		**	Typically, this is located next to a door. The unit will then travel on to a clear
		**	terrain area and enter normal game processing.
		*/
		Coord ExitCoordinate;

		/*
		**	When determine which cell to head toward when exiting a building, use the
		**	list elaborated by this variable. There are directions of exit that are
		**	more suitable than others. This list is here to inform the system which
		**	directions those are.
		*/
		Cell const * ExitList;

		/*
		**	This is the starting facing to give this building when it first
		**	gets constructed. The facing matches the final stage of the
		**	construction animation.
		*/
		Dir256 StartFace;

		/*
		**	Each building type produces and consumes power. These values tell how
		**	much.
		*/
		int Power;
		int Drain;

		/*
		**	This is the size of the building. This size value is a rough indication
		**	of the building's "footprint".
		*/
		BSizeType Size;

		// In units of 200 leptons.
		int ZHeight;

		// Unused.
		int MidPoint;

		int DoorStages;

		/**********************************************************************
		**	For each stage that a building may be in, its animation is controlled
		**	by this structure. It dictates the starting and length of the animation
		**	frames needed for the specified state. In addition it specifies how long
		**	to delay between changes in animation. With this data it is possible to
		**	control the appearance of all normal buildings. Turrets and SAM sites are
		**	an exception since their animation is not merely cosmetic.
		*/
		struct AnimControlType {
			int	Start;			// Starting frame of animation.
			int	Count;			// Number of frames in this animation.
			int	Rate;			// Number of ticks to delay between each frame.

			template<typename S>
			void Serialize(S & stream)
			{
				stream.Serialize(Start);
				stream.Serialize(Count);
				stream.Serialize(Rate);
			}
		};
		AnimControlType Anims[BSTATE_COUNT] = {};

		struct AnimDataType {
			char Anim[16];

			char AnimDamaged[16];

			// In pixels.
			Point2D Location;

			char ZAdjust;

			char YSort;

			// The animation pauses if the building has no power.
			bool Powered;

			// The animation is removed if the building has no power.
			bool PoweredLight;

			template<typename S>
			void Serialize(S & stream)
			{
				stream.Serialize(Anim);
				stream.Serialize(AnimDamaged);
				stream.Serialize(Location);
				stream.Serialize(ZAdjust);
				stream.Serialize(YSort);
				stream.Serialize(Powered);
				stream.Serialize(PoweredLight);
			}
		};

		AnimDataType AnimData[BANIM_COUNT];

		// Maximum number of upgrades.
		int Upgrades;

		ShapeSet const * DeployingAnim;

		ShapeSet const * UnderDoorAnim;

		ShapeSet const * DoorAnim;

		// Loaded, but never drawn.
		ShapeSet const * SpecialZOverlay;

		int SpecialZOverlayZAdjust;

		ShapeSet const * BibShape;

		int NormalZAdjust;

		int AntiAirValue;
		int AntiArmorValue;
		int AntiInfantryValue;

		Point2D ZShapePointMove;

		Rect DrawRect;

		short ExtraLight;

		bool IsCanTogglePower;

		bool HasSpotlight;

		bool IsTemple;

		bool IsPlug;

		bool IsHoverPad;

		/*
		**	Is this building allowed to be considered for building adjacency
		**	checking? If false, then building off of (or adjacent to) this building
		**	is not considered.
		*/
		bool IsBase;

		/*
		**	This flag controls whether the building is equiped with a dirt
		**	bib or not. A building with a bib has a dirt patch automatically
		**	attached to the structure when it is placed.
		*/
		bool IsBibbed;

		/*
		**	If this building is a special wall type, such that it exists as a building
		**	for purposes of construction but transforms into an overlay wall object when
		**	it is placed on the map, then this flag will be true.
		*/
		bool IsWall;

		/*
		**	Certain building types can be captures by enemy infantry. For those
		**	building types, this flag will be true. Typically, military or hardened
		**	structures such as turrets cannot be captured.
		*/
		bool IsCaptureable;

		/*
		**	Does this building require power to function? Usually, this isn't the case. The building
		**	normally either has no effect by power level or is gradually reduced in effectiveness. This
		**	flag is for those buildings that completely cease to function when the power drops below
		**	full.
		*/
		bool IsPowered;

		/*
		**	If this flag is true, then the building cannot be sold even if it could have been built. This
		**	is especially useful for mines which can be built but cannot be sold.
		*/
		bool IsUnsellable;

		bool IsRadar;

		bool IsHasChargeAnim;

		// Despite the name, the special animation shows how much Tiberium is stored.
		bool IsSiloDamage;

		bool IsCanUnitRepair;

		bool IsCanUnitReload;

		// Unused.
		bool IsFlat;

		bool IsDockUnload;

		// Unused.
		bool IsRecoilless;

		bool IsHasStupidGuardMode;

		bool IsBridgeRepairHut;

		bool IsGate;

		bool IsSAM;

		bool IsConstructionYard;

		bool IsNukeSilo;

		bool IsRefinery;

		bool IsWeeder;

		bool IsWeaponsFactory;

		bool IsLaserFencePost;

		bool IsLaserFence;

		bool IsFirestormWall;

		bool IsHospital;

		bool IsArmory;

		bool IsEMPulseCannon;

		bool IsTickTank;

		bool IsTurretAnimAVoxel;

		bool IsCloakGenerator;

		bool IsSensorArray;

		bool IsICBMLauncher;

		bool IsArtillary;

		bool IsHelipad;

		bool IsGDIBarracks;

		bool IsNODBarracks;

		SuperWeaponType SuperWeapon;

		SuperWeaponType SuperWeapon2;

		// Number of frames, without the damaged ones.
		int GateStages;

		// -1 to add one level. Otherwise, the building can't have any upgrades yet.
		int PowersUpToLevel;

		char VoxelBarrelFile[15 + 1];

		double VoxelBarrelScale;

		Point3D VoxelBarrelOffsetToPitchPivotPoint;

		Point3D VoxelBarrelOffsetToRotatePivotPoint;

		Point3D VoxelBarrelOffsetToBuildingPivotPoint;

		Point3D VoxelBarrelOffsetToBarrelEnd;

		int TurretChargeAnimRate;

		Dir256 StartPitch;

		bool IsLimpetMine;

		bool IsMobileWar;

		// Only makes the building a mobile deployer. The cloak field needs IsCloakGenerator.
		bool IsMobileStealth;

		bool IsJuggernaut;

		bool IsCoreDefender;

		bool IsBarrelAnimAVoxel;

		bool IsTurretAnimExclusive;

		bool IsDamagedDoor;

		bool IsInvisibleInGame;

		bool IsTerrainPalette;

		bool IsCanPlaceAnywhere;

		// Unused.
		bool IsExtraDamageStage;

		bool CanAIBuildThis;

		bool IsBaseDefense;

		bool IsSortCameoAsBaseDefense;

		// Sensor arrays use this radius, too.
		char CloakRadiusInCells;

		bool IsDemandLoad;

		bool IsDemandLoadBuildup;

		bool IsThreatRatingNode;

		// Money for capturing the building from a neutral house.
		int ProduceCashStartup;
		bool IsProduceCashStartupOneTime;

		// Negative to take money. The delay is in frames.
		int ProduceCashAmount;
		int ProduceCashDelay;

		// 0 or less for no limit.
		int ProduceCashBudget;
		bool IsProduceCashResetOnCapture;

		char TheaterImageFile[19 + 1];

		bool IsWallOwner;

		/*---------------------------------------------------------------------------
		**	This is the building type explicit constructor.
		*/
		BuildingTypeClass(char const * ininame = NULL);
		virtual ~BuildingTypeClass() override;

		virtual ClassID Class_ID(void) const override;

		virtual void Serialize(SaveStreamClass & stream) override;
		virtual void Post_Load(void) override;

		static StructType From_Name(char const * name);
		static StructType From_Given_Name(char const * name);
		static void Init(TheaterType theater);
		static void Load_Uncached_Art(TheaterType theater);
		static void Post_Load_Game(void);
		static void One_Time(void);
		static BuildingTypeClass * Find_Or_Make(char const * name);

		int Width(void) const;
		int Height(bool bib=false) const;

		virtual RTTIType Fetch_RTTI(void) const override;
		virtual void Compute_CRC(CRCEngine & crc) const override;
		virtual int Fetch_Heap_ID(void) const override;

		virtual bool Read_INI(CCINIClass const & ini) override;
		int Flush_For_Placement(Cell const & cell, HouseClass * house) const;
		virtual int Cost_Of(HouseClass * house = NULL) const override;
		bool Is_Pad_Aircraft_Dock(void) const;
		virtual Coord const Coord_Fixup(Coord const & coord) const override;
		virtual int Max_Pips(void) const override;
		virtual Point3D Pixel_Dimensions(void) const override;
		virtual Point3D Lepton_Dimensions(void) const override;
		virtual bool Create_And_Place(Cell const & cell, HouseClass * house = NULL) const override;
		virtual ObjectClass * Create_One_Of(HouseClass * house) const override;
		virtual Cell const * Occupy_List(bool placement=false) const override;
		void Fetch_Building_Normal_Image(TheaterType theater);
		void Fetch_Building_Voxel_Image(void);
		virtual void const * Get_Buildup_Data(void) const;
		virtual bool Legal_Placement(Cell const & pos, HouseClass * house = NULL) const override;

		bool Is_Factory(void) const {return(ToBuild != RTTI_NONE);}
		unsigned Served_Categories(void) const;
		bool Serves_Queue(ProductionQueueType queue) const;

		auto Served_Queues(void) const
		{
			return(ProductionQueueType::Of_Kind(ToBuild, PRODCAT_MAX)
				| std::views::filter([this](ProductionQueueType queue) {return(Serves_Queue(queue));}));
		}

		bool Places_Vehicles_Beside(void) const;
		virtual int Raw_Cost(void) const override;

		Cell const * Exit_List(void) const;
		Rect Get_Draw_Rect(void);

		static int Get_Max_Drain(DynamicVectorClass<BuildingTypeClass *> const & list);
		static void Post_Read_Tile_Fixup(void);
		bool Can_Always_Undeploy(void) const;
		bool Is_Mobile_Deployer(void) const;
		virtual bool Is_Immune_To_EMP(void) const override;
		Dir256 Deploy_Facing(void) const;
		void Calculate_Base_Defense_Values(void);

	public:

		static void const * PowerOffShapes;

		static void const * WrenchShapes;

		static int SizeWidth[BSIZE_COUNT];
		static int SizeHeight[BSIZE_COUNT];

	private:

		static Cell const OccupyLists[BSIZE_COUNT][24];

		static Cell const ExitLists[BSIZE_COUNT][30];

		void Init_Anim(BStateType state, int start, int count, int rate) const;
		void Load_Uncached_Shapes(TheaterType theater);
		void Buildup_Name(char * fullname, TheaterType theater) const;
		void Init_Buildup_Anim(void);
};

inline BuildingTypeClass * AbstractClass::As_BuildingTypeClass(void) { return(dynamic_cast<BuildingTypeClass *>(this)); }
inline BuildingTypeClass const * AbstractClass::As_BuildingTypeClass(void) const { return(dynamic_cast<BuildingTypeClass const *>(this)); }

extern BSurface * CloakingSurface;
