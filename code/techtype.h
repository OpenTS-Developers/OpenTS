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

#include "_weapon.h"
#include "classids.h"
#include "objtype.h"
#include "typelist.h"

#include <optional>

#include "category.hh"
#include "mission.hh"
#include "mph.hh"
#include "mzone.hh"
#include "pip.hh"
#include "speed.hh"
#include "tzonescan.hh"

class VoxelAnimTypeClass;
class UnitTypeClass;
class ParticleSystemTypeClass;
class AnimTypeClass;
class WeaponTypeClass;

/***************************************************************************
**	This class is the common data for all objects that can be owned, produced,
**	or delivered as reinforcements. These are objects that typically contain
**	crews and weapons -- the fighting objects of the game.
*/
class TechnoTypeClass : public ObjectTypeClass
{
		typedef ObjectTypeClass BASECLASS;

	public:

		enum {
			WEAPON_SLOT_COUNT = 3,

			// The third slot is the Elite weapon. It replaces the primary weapon of elite units.
			FIRING_SLOT_COUNT = 2
		};

		// Empty until the section of the type has been read, because the default depends on the RTTI.
		std::optional<float> CollateralDamageCoefficient;

		// Frames per step of the animation.
		int WalkRate;

		AbilityFlagsType VeteranAbilities;
		AbilityFlagsType EliteAbilities;

		double SpecialThreatValue;

		double MyEffectivenessCoefficient;
		double TargetEffectivenessCoefficient;
		double TargetSpecialThreatCoefficient;
		double TargetStrengthCoefficient;
		double TargetDistanceCoefficient;

		double ThreatAvoidanceCoefficient;

		// In leptons.
		int SlowdownDistance;

		double DeaccelerationFactor;
		double AccelerationFactor;

		// Frames per stage.
		int CloakingSpeed;

		TypeList<VoxelAnimTypeClass const *> DebrisTypes;
		TypeList<int> DebrisMaximums;

		ClassID Locomotor;

		double VoxelCenterY;
		double VoxelCenterX;

		double Weight;

		// Unused.
		double PhysicalSize;

		MissionType InitialMission;

		// In radians. PitchSpeed is a fraction of the maximum speed.
		double RollAngle;
		double PitchSpeed;
		double PitchAngle;

		// If negative, this limits how many can ever be produced, even if some of them are
		// destroyed.
		int BuildLimit;

		CategoryType Category;

		double DeployTime;

		// The pitch of the barrel without a target, as 256ths of a circle.
		int FireAngle;

		PipScaleType PipScale;

		std::optional<int> MaxPips;

		TypeList<BuildingTypeClass const *> Dock;

		BuildingTypeClass *DeploysInto;
		UnitTypeClass *UndeploysInto;

		UnitTypeClass const * UnloadingClass;

		TypeList<int> VoiceSelect;
		TypeList<int> VoiceMove;
		TypeList<int> VoiceAttack;
		TypeList<int> VoiceDie;
		TypeList<int> VoiceFeedback;	// Given when the object is first badly hurt.

		// The first is played when an aircraft takes off or a building deploys, the second when it
		// lands or undeploys.
		VocType AuxSound1;
		VocType AuxSound2;

		/*
		**	This specifies the zone that an object of this type should recognize. Zones
		**	of this type or lower will be considered "possible to travel to".
		*/
		MZoneType MZone;

		/*
		**	When determining threat, the range can be overridden to be the value
		**	specified here. Otherwise, the range for enemy scan is equal to the
		**	longest weapon range the object has. If the value is zero, then the
		**	weapon range is used.
		*/
		LEPTON ThreatRange;

		int LeadershipRating;

		int MaxDebris;

		/*
		**	If this is a transporter object (e.g., hovercraft, chinook, APC), then this
		**	value specifies the total passenger size it may carry at once.
		*/
		int MaxPassengers;

		int Size;

		int SizeLimit;

		bool IsVehicleTransport;

		VocType EnterTransportSound;
		VocType LeaveTransportSound;

		/*
		**	Most objects have the ability to reveal the terrain around themselves.
		**	This sight range (expressed in cell distance) is specified here. If
		**	this value is 0, then this unit never reveals terrain. Bullets are
		**	typically of this nature.
		*/
		int SightRange;

		/*
		**	This is the credit cost to produce this object (presuming production is
		**	allowed).
		*/
		int Cost;

		// The credits for selling it. If -1, they are calculated from the cost.
		int Soylent;

		// In leptons. If -1, the value from the general rules is used.
		int FlightLevel;

		/*
		**	The tech level that this object can be produced at.
		*/
		int Level;

		/*
		**	This specifies the building prerequisites required before an object
		**	of this type can be produced.
		*/
		TypeList<int> Prerequisite;

		/*
		**	The risk and reward values are used to determine targets and paths
		**	toward targets. When heading toward a target, a path of least
		**	risk will be followed. When picking a target, the object of
		**	greatest reward will be selected. The values assigned are
		**	arbitrary.
		*/
		int Risk;
		int Reward;

		/*
		**	This value indicates the maximum speed that this object can achieve.
		*/
		MPHType MaxSpeed;

		/*
		**	This indicates the speed (locomotion) type for this unit. Through this
		**	value the movement capabilities are deduced.
		*/
		SpeedType Speed;

		/*
		**	This is the maximum number of ammo shots this object can hold. If
		**	this number is -1, then this indicates unlimited ammo.
		*/
		int MaxAmmo;

		/*
		**	This is a bit field representing the houses that are allowed to
		**	own (by normal means) this particular object type. This value is
		**	typically used in production contexts. It is possible for a side
		**	to take possession of an object type otherwise not normally allowed.
		**	This event usually occurs as a result of capture.
		*/
		int Ownable;

		bool IsAllowedToStartInMultiplayer;

		/*
		**	This is the small icon image that is used to display the object in
		**	the sidebar for construction selection purposes.
		*/
		TStringID<24> CameoFilename;
		const void * CameoData;

		int CameoSortOrder;

		/*
		**	The number of animation frames allotted to rotation is specified here.
		**	For an object that has no rotation, this value will be 1. For normal
		**	vehicles this value will be 32. There are some special case units that
		**	have intermediate rotation frames.
		*/
		int Rotation;

		/*
		**	This is the rotational speed of the object. This value represents the
		**	turret or body rotation speed expresses as 360/256ths rotation steps per
		**	game tick.
		*/
		int ROT;

		/*
		**	This is the distance along the centerline heading in the direction the body
		**	is facing used to reach the center point of the turret. This distance is
		**	in leptons.
		*/
		LEPTON TurretOffset;

		/*
		**	Points you're awarded for destroying an object of this type, and
		**	points you lose if you lose an object of this type.
		*/
		int Points;

		/*
		**	This is the default explosion to use when this vehicle is destroyed.
		*/
		TypeList<AnimTypeClass const *> Explosion;

		TypeList<AnimTypeClass const *> ScrapExplosion;

		ParticleSystemTypeClass const * NaturalParticleSystem;
		TPoint3D<int> NaturalParticleLocation;

		TypeList<ParticleSystemTypeClass const *> DamageParticleSystems;
		TPoint3D<int> DamageSmokeOffset;

		int ShadowIndex;

		/*
		**	This is the Tiberium storage capacity of the building. The sum of all
		**	building's storage capacity is used to determine how much Tiberium can
		**	be accumulated.
		*/
		int Capacity;

		bool TurretNotExportedOnGround;

		/*
		**	These are the weapons that this techno object is armed with.
		*/
		WeaponDataStruct Weapons[WEAPON_SLOT_COUNT];

		bool IsTypeImmune;

		bool IsDetectDisguise;

		bool IsMoveToShroud;

		bool IsTrainable;

		bool IsDamageSparks;

		bool IsTargetLaser;

		bool IsImmuneToVeins;

		std::optional<bool> IsImmuneToEMP;

		std::optional<ProdCategoryType> ProductionCategory;

		TargetZoneScanType TargetZoneScan;

		bool IsTiberiumHeal;

		bool IsCloakStop;

		bool IsTrain;

		bool IsDropship;

		bool IsToProtect;

		// Unused.
		bool IsDisableable;

		bool IsUnbuildable;

		/*
		**	Is this object ownable by all sides in a multiplayer game? There are some
		**	special case objects that need this override ability.
		*/
		bool IsDoubleOwned;

		/*
		**	If this object should be completely and always invisible to the enemy, then
		**	this flag will be true.
		*/
		bool IsInvisible;

		bool IsRadarVisible;

		/*
		**	If this object can serve as a good leader for a group selected
		**	series of objects, then this flag will be true. Unarmed or
		**	ability challenged units do not make good leaders. This flag is
		**	also used to indicate the primary factory when dealing with
		**	buildings.
		*/
		bool IsLeader;

		/*
		**	Does this object have the ability to detect the presence of a nearby
		**	cloaked object?
		*/
		bool IsScanner;
		int SensorsSight;

		/*
		**	If this object is always given its proper name rather than a generic
		**	name, then this flag will be true. Typically, civilians and Dr. Moebius
		**	fall under this category.
		*/
		bool IsNominal;

		/*
		**	Does this object type contain a rotating turret?  Gun emplacements, SAM launchers,
		**	and many vehicles contain a turret. If a turret is present, special rendering and
		**	combat logic must be performed.
		*/
		bool IsTurretEquipped;

		/*
		**	Certain objects can be repaired. For buildings, they repair "in place". For units,
		**	they must travel to a repair center to be repaired. If this flag is true, then
		**	allow the player or computer AI to repair the object.
		*/
		bool IsRepairable;

		/*
		**	Does this object contain a crew?  If it does, then when the object is destroyed, there
		**	is a distinct possibility that infantry will "pop out". Only units with crews can
		**	become "heros".
		*/
		bool IsCrew;

		/*
		**	This tells whether this unit should EVER be remapped when it is displayed
		**	on the tactical map. Normally, the unit is remapped, but for certain civilian
		**	object, remapping is not to be performed, regardless of owner.
		*/
		bool IsRemappable;

		/*
		**	Is the unit capable of cloaking?  Only Stealth Tank can do so now.
		*/
		bool IsCloakable;

		bool IsUnderwater;

		/*
		**	Can this object self heal? Mammoth tanks from C&C had this feature.
		*/
		bool IsSelfHealing;

		// If one of these is negative, the value from the general rules is used. The rate is in
		// minutes, and the cap is a health ratio.
		int SelfHealingStep;
		double SelfHealingRate;
		double SelfHealingCap;

		bool IsMechanic;
		bool IsOmniHealer;

		/*
		**	If this object explodes violently when destroyed, then this flag will be true.
		**	The type of explosion is based on the warhead type and the damage generated
		**	corresponds to the full strength of the object.
		*/
		bool IsExploding;

		bool IsNoAutoFire;

		/*
		**	Some units are equipped with a rotating radar dish. These units have special
		**	animation processing. The rotating radar dish is similar to a turret, but
		**	always rotates and does not affect combat.
		*/
		bool IsRadarEquipped;

		/*
		**	If this building really only has cosmetic idle animation, then this flag will be
		**	true if this animation should run at a relatively constant rate regardless of game
		**	speed setting.
		*/
		bool IsRegulated;

		bool IsManualReload;

		// Unused.
		bool IsVisibleLoad;

		bool IsLightningRod;

		bool IsHunterSeeker;

		/*
		**	Can this unit squash infantry?  If it can then if the player selects
		**	an (enemy) infantry unit as the movement target, it will ride over and
		**	squish the infantry unit.
		*/
		bool IsCrusher;

		bool IsTiltsWhenCrushes;

		bool IsSubterranean;

		/*
		**	Should player controlled vehicles automatically try to crush nearby infantry
		**	instead of required the player to manually direct them to crush.
		*/
		bool IsAutoCrush;

		bool IsAccelerates;

		// Change the depth at which the unit is drawn. If several apply, only the highest value is
		// used.
		int ZFudgeCliff;
		int ZFudgeColumn;
		int ZFudgeTunnel;
		int ZFudgeBridge;

		std::string Description;

		VocType CloakSound;
		VocType UncloakSound;

		// If these aren't above 0, the sight range of the lower rank is used.
		int VeteranSightRange;

		int EliteSightRange;

		// In minutes. If this isn't above 0, the value from the general rules is used.
		double ReloadRate;

		// Only for vehicles and aircraft. Buildings use SurvivorRate and SurvivorDivisor.
		int CrewCount;

		/*
		 * Should this unit not be scored when killed, granting no points, XP, or being counted on kill counters.
		 * This also makes the unit not be added or removed to the owner house object totals.
		 * Has no impact on house loss trackers, still counting them as objects that were destroyed.
		 */
		bool IsDontScore;

		//--------------------------------------------------------------------
		TechnoTypeClass(char const * ininame, SpeedType speed);
		virtual ~TechnoTypeClass() override;

		virtual void Serialize(SaveStreamClass & stream) override;
		virtual void Post_Load(void) override;

		virtual void Compute_CRC(CRCEngine & crc) const override;
		bool Is_Two_Shooter(void) const;
		virtual bool Is_Immune_To_EMP(void) const;
		virtual ProductionQueueType Production_Queue(void) const override;
		virtual bool Legal_Placement(Cell const & pos, HouseClass * house) const;
		virtual int Raw_Cost(void) const;
		int Max_Passengers(void) const {return(MaxPassengers);}
		TypeList<AnimTypeClass const *> const & Explosion_Set(void) const;
		virtual int Repair_Cost(void) const;
		virtual int Repair_Step(void) const;
		int Self_Heal_Step(void) const;
		double Self_Heal_Rate(void) const;
		double Self_Heal_Cap(void) const;
		virtual int Flight_Level(void) const;
		virtual void const * Get_Cameo_Data(void) const override;
		virtual int Cost_Of(HouseClass * house = NULL) const override;
		virtual int Time_To_Build(void) const override;
		virtual int Get_Ownable(void) const override;
		virtual int Max_Pips(void) const override;
		bool In_Range(Coord const & coord, AbstractClass * target, WeaponTypeClass * weapon) const;
		virtual bool Read_INI(CCINIClass const & ini) override;
		double Get_Reload_Rate() const;

		WeaponDataStruct const * Get_Weapon(int which) const;
		void Set_Weapon(WeaponDataStruct const & weapon, int which);

		/*
		**	This is a pointer to the wake shape (as needed by the gunboat).
		*/
		static void const * WakeShapes;
};
