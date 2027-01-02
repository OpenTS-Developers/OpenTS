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

/* $Header: /CounterStrike/RULES.H 1     3/03/97 10:25a Joe_bostic $ */
/***********************************************************************************************
 ***              C O N F I D E N T I A L  ---  W E S T W O O D  S T U D I O S               ***
 ***********************************************************************************************
 *                                                                                             *
 *                 Project Name : Command & Conquer                                            *
 *                                                                                             *
 *                    File Name : RULES.H                                                      *
 *                                                                                             *
 *                   Programmer : Joe L. Bostic                                                *
 *                                                                                             *
 *                   Start Date : 05/12/96                                                     *
 *                                                                                             *
 *                  Last Update : May 12, 1996 [JLB]                                           *
 *                                                                                             *
 * - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - */

#pragma once

#include "ccini.h"
#include "face.h"
#include "mission.h"
#include "powerup.h"
#include "prodqueue.h"

#include "anim.hh"
#include "crate.hh"
#include "diff.hh"
#include "ground.hh"
#include "land.hh"
#include "mission.hh"

#include <array>
#include <vector>

class AircraftTypeClass;
class AnimTypeClass;
class BuildingTypeClass;
class BulletTypeClass;
class CRCEngine;
class InfantryTypeClass;
class OverlayTypeClass;
class ParticleSystemTypeClass;
class SaveStreamClass;
class SmudgeTypeClass;
class UnitTypeClass;
class VoxelAnimTypeClass;
class WarheadTypeClass;
class TerrainTypeClass;
class WeaponTypeClass;

namespace StateHash
{
	struct Checkpoint;
}

class DifficultyClass
{
	public:
		double FirepowerBias;
		double GroundspeedBias;
		double AirspeedBias;
		double ArmorBias;
		double ROFBias;
		double CostBias;
		double BuildSpeedBias;

		double RepairDelay;
		double BuildDelay;

		bool IsBuildSlowdown;	// Unused.
		bool IsWallDestroyer;
		bool IsContentScan;

		template<typename S>
		void Serialize(S & stream)
		{
			stream.Serialize(FirepowerBias);
			stream.Serialize(GroundspeedBias);
			stream.Serialize(AirspeedBias);
			stream.Serialize(ArmorBias);
			stream.Serialize(ROFBias);
			stream.Serialize(CostBias);
			stream.Serialize(BuildSpeedBias);
			stream.Serialize(RepairDelay);
			stream.Serialize(BuildDelay);
			stream.Serialize(IsBuildSlowdown);
			stream.Serialize(IsWallDestroyer);
			stream.Serialize(IsContentScan);
		}
};

class RulesClass
{
	public:
		RulesClass(void);
		~RulesClass(void);

		void Initialize(CCINIClass const & ini);
		void Set_Baseline(void) const;

		bool Addition(CCINIClass const & ini);

		bool Special_Weapons(CCINIClass const & ini);
		bool Audio_Visual_Rules(CCINIClass const & ini);
		bool Crate_Rules(CCINIClass const & ini);
		bool Combat_Damage(CCINIClass const & ini);
		bool Color_Schemes(CCINIClass const & ini);

		bool General(CCINIClass const & ini);
		bool Production_Categories(CCINIClass const & ini);
		bool MPlayer(CCINIClass const & ini);
		bool Heap_Maximums(CCINIClass const & ini);

		bool Do_InfantryTypes(CCINIClass const & ini);
		bool Do_HouseTypes(CCINIClass const & ini);
		bool Do_VehicleTypes(CCINIClass const & ini);
		bool Do_AircraftTypes(CCINIClass const & ini);
		bool Do_Sides(CCINIClass const & ini);
		bool Do_Theaters(CCINIClass const & ini);
		bool Do_SuperWeaponTypes(CCINIClass const & ini);
		bool Do_BuildingTypes(CCINIClass const & ini);
		bool Do_TerrainTypes(CCINIClass const & ini);
		bool Do_TeamTypes(CCINIClass const & ini);
		bool Do_SmudgeTypes(CCINIClass const & ini);
		bool Do_OverlayTypes(CCINIClass const & ini);
		bool Do_AnimTypes(CCINIClass const & ini);
		bool Do_VoxelAnimTypes(CCINIClass const & ini);
		bool Do_WeaponTypes(CCINIClass const & ini);
		bool Do_ArmorTypes(CCINIClass const & ini);
		bool Do_WarheadTypes(CCINIClass const & ini);
		bool Do_ParticleTypes(CCINIClass const & ini);
		bool Do_ParticleSystemTypes(CCINIClass const & ini);
		bool Do_Tiberiums(CCINIClass const & ini);

		bool AI(CCINIClass const & ini);
		bool Powerups(CCINIClass const & ini);
		bool Land_Types(CCINIClass const & ini);
		bool IQ(CCINIClass const & ini);
		bool Jumpjet_Controls(CCINIClass const & ini);
		bool Difficulty(CCINIClass const & ini);
		bool Do_Movies(CCINIClass const & ini);
		bool Objects(CCINIClass const & ini);

		void Save(SaveStreamClass & stream);
		void Load(SaveStreamClass & stream);

		void Serialize(SaveStreamClass & stream);
		void Compute_CRC(CRCEngine & crc, std::vector<StateHash::Checkpoint> * checkpoints = nullptr) const;

		void Detach(AbstractClass const * target, bool all = true);

		static int Get_Rule_Unique_ID(void);
		static int Get_Art_Unique_ID(void);
		static int Get_AI_Unique_ID(void);

		static void Load_Art_INI(void);

	public:
		int AmmoCrateDamage;	// Damage of an exploding barrel (IsExplosive overlay).

		UnitTypeClass const * LargeVisceroid;
		UnitTypeClass const * SmallVisceroid;

		UnitTypeClass const * UnloadingHarvester;

		int AttackingAircraftSightRange;	// In cells.

		double TunnelSpeed;	// Multiplies the speed of the unit.

		double TiberiumHeal;	// Minutes between two healing steps.

		TypeList<BuildingTypeClass const *> HSBuilding;

		bool IsFreeMCV;	// Unused.

		bool IsBerzerkAllowed;

		Dir256 PoseDir;

		AnimTypeClass const * DropPodPuff;	// Unused.

		int WaypointAnimationSpeed;	// Frames per step of the animation.

		AnimTypeClass const * BarrelExplode;
		TypeList<VoxelAnimTypeClass const *> BarrelDebris;
		ParticleSystemTypeClass const *BarrelParticle;

		float RadarEventColorSpeed;

		int RadarEventMinRadius;	// In radar pixels.

		float RadarEventSpeed;	// Radar pixels per frame by which the box shrinks.

		float RadarEventRotationSpeed;	// Radians per frame.

		int FlashFrameTime;	// In frames.

		int RadarCombatFlashTime;	// In frames.

		int MaxWaypointPathLength;

		AnimTypeClass const * Wake;

		AnimTypeClass const * FlamingInfantry;

		double AITriggerSuccessWeightDelta;
		double AITriggerFailureWeightDelta;
		double AITriggerTrackRecordCoefficient;	// Only used after a failure.

		int VeinholeMonsterStrength;	// Unused.

		int MaxVeinholeGrowth;

		// In frames. Up to half is added at random.
		int VeinholeGrowthRate;
		int VeinholeShrinkRate;

		AnimTypeClass const * VeinAttack;

		int VeinDamage;

		int MaximumQueuedObjects;

		int AircraftFogReveal;	// In cells.

		OverlayTypeClass const * WoodCrateImg;
		OverlayTypeClass const * CrateImg;

		OverlayTypeClass const * WaterCrateImg;	// If this is NULL, no crates appear on water.

		TypeList<AnimTypeClass const *> DropPod;

		TypeList<AnimTypeClass const *> DeadBodies;

		TypeList<AnimTypeClass const *> MetallicDebris;

		TypeList<AnimTypeClass const *> BridgeExplosions;

		VocType DigSound;
		AnimTypeClass const * Dig;

		AnimTypeClass const * IonBlast;
		AnimTypeClass const * IonBeam;

		AnimTypeClass const * InfantryExplode;

		AnimTypeClass const * AtmosphereEntry;

		TypeList<int> PrerequisitePower;
		TypeList<int> PrerequisiteFactory;
		TypeList<int> PrerequisiteBarracks;
		TypeList<int> PrerequisiteRadar;
		TypeList<int> PrerequisiteTech;

		VocType GateUpSound;
		VocType GateDownSound;

		int JumpjetTurnRate;

		int JumpjetSpeed;	// Leptons per frame.

		double JumpjetClimb;	// Leptons per frame.

		int JumpjetCruiseHeight;	// In leptons.

		double JumpjetAcceleration;	// Leptons per frame, added every frame.

		double JumpjetWobblesPerSecond;	// Assumes 15 frames per second.

		int JumpjetWobbleDeviation;	// In leptons.

		// One value per RadarEventType, in cells.
		TypeList<int> RadarEventSuppressionDistances;

		// In frames.
		TypeList<int> RadarEventVisibilityDurations;

		TypeList<int> RadarEventDurations;

		int IonCannonDamage;

		int RailgunDamageRadius;	// In leptons.

		double ZoomInFactor;

		double ConditionRedSparkingProbability;

		double ConditionYellowSparkingProbability;

		int TiberiumExplosionDamage;

		int TiberiumStrength;	// Unused.

		double MinLowPowerProductionSpeed;

		double MultipleFactory;	// Build time factor for each additional factory. 0 turns it off.

		int MultipleFactoryCap;	// Maximum number of factories that count. 0 is no limit.

		int CraterLevel;	// 0 (no craters) to 4 (deepest), for meteors.

		double TreeFlammability;	// 0 to 1.

		double MissileSpeedVar;	// Unused.

		double MissileROTVar;

		WeaponTypeClass const * DropPodWeapon;

		int DropPodHeight;	// In leptons.

		int DropPodSpeed;	// Minimum speed, in leptons per frame.

		double DropPodAngle;	// In radians.

		double ScrollMultiplier;

		double CrewEscape;	// 0 to 1.

		int ShakeScreen;	// Cost of a building per shake. 0 turns it off.

		int HoverHeight;	// In leptons.

		double HoverBob;	// Minutes per cycle.

		double HoverBoost;

		double HoverAcceleration;	// Minutes until full speed.

		double HoverBrake;	// Minutes from full speed to a stop.

		double HoverDampen;	// The vertical speed is multiplied by this every frame.

		double PlacementDelay;	// Minutes until the AI tries again.

		std::array<bool, ProductionQueueType::COUNT> AISharedQueues;	// See ProductionQueueType::Index.

		ProductionCategoryList ProductionCategories;

		TypeList<VoxelAnimTypeClass const *> ExplosiveVoxelDebris;	// Unused.
		VoxelAnimTypeClass const * TireVoxelDebris;					// Unused.
		VoxelAnimTypeClass const * ScrapVoxelDebris;				// Unused.
		int BridgeVoxelMax;											// Unused.

		int CloakingStages;

		int RevealTriggerRadius;	// In cells. Used if the trigger has no radius.

		// Compared with the weight of the unit.
		double IceCrackingWeight;

		double IceBreakingWeight;

		double ShipSinkingWeight;

		TypeList<int> IceCrackSounds;

		TypeList<int> IceBreakSounds;

		// If this is 2, cells directly behind cliffs become impassable. 0 and 1 have no effect.
		signed char CliffBackImpassability;

		double VeteranRatio;	// A unit is promoted after it destroyed this many times its cost.

		// A bonus: 0.5 is 50% more.
		double VeteranCombat;

		double VeteranSpeed;

		double VeteranSight;

		double VeteranArmor;

		double VeteranROF;

		double VeteranCap;	// Maximum experience. 1 is veteran and 2 is elite.

		VocType CloakSound;

		VocType SinkingSound;

		VocType SellSound;

		VocType GameClosed;

		VocType IncomingMessage;

		VocType SystemError;

		VocType OptionsChanged;

		VocType GameForming;

		VocType PlayerLeft;

		VocType PlayerJoined;

		VocType Construction;	// Unused.

		// The first sound is for more credits, the second for less.
		TypeList<int> CreditTicks;

		VocType CrumbleSound;

		VocType BuildingSlam;

		VocType RadarOn;

		VocType RadarOff;

		VocType ScoldSound;

		VocType TeslaCharge;

		VocType TeslaZap;	// Unused.

		VocType GenericClick;

		VocType GenericBeep;

		VocType BlowupSound;

		VocType HealCrateSound;

		VocType ChuteSound;

		VocType StopSound;

		VocType GuardSound;

		VocType ScatterSound;

		VocType DeploySound;

		VocType LightningSound;

		double WorstLowPowerBuildRateCoefficient;
		double BestLowPowerBuildRateCoefficient;

		double WallBuildSpeedCoefficient;

		double ChargeToDrainRatio;

		double DamageToFirestormDamageCoefficient;

		double TrackedUphill;

		double TrackedDownhill;

		double WheeledUphill;

		double WheeledDownhill;

		int SpotlightMovementRadius;	// In leptons.

		int SpotlightLocationRadius;	// In leptons.

		double SpotlightSpeed;	// Radians per frame.

		double SpotlightAcceleration;	// Radians per frame, added every frame.

		double SpotlightAngle;	// In radians.

		int SpotlightRadius;

		FacingType WindDirection;

		LEPTON CameraRange;	// Unused.

		int FlightLevel;	// In leptons.

		VocType BuildingDrop;

		TypeList<SmudgeTypeClass const *> Scorches;		// Unused.
		TypeList<SmudgeTypeClass const *> Scorches1;	// Unused.
		TypeList<SmudgeTypeClass const *> Scorches2;	// Unused.
		TypeList<SmudgeTypeClass const *> Scorches3;	// Unused.
		TypeList<SmudgeTypeClass const *> Scorches4;	// Unused.
		TypeList<SmudgeTypeClass const *> Craters;		// Unused.

		BuildingTypeClass const * RepairBay;

		// The first gate of each side joins walls to the east and west, the second to the north and
		// south.
		BuildingTypeClass const * GDIGateOne;
		BuildingTypeClass const * GDIGateTwo;
		BuildingTypeClass const * NodGateOne;
		BuildingTypeClass const * NodGateTwo;

		BuildingTypeClass const * WallTower;

		// Copied to the first two sides. Use the values in SideClass.
		BuildingTypeClass const * GDIPowerPlant;
		BuildingTypeClass const * GDIPowerTurbine;
		BuildingTypeClass const * NodRegularPower;
		BuildingTypeClass const * NodAdvancedPower;

		BuildingTypeClass const * GDIFirestormGenerator;

		// Copied to the first two sides. Use the values in SideClass.
		UnitTypeClass const * GDIHunterSeeker;
		UnitTypeClass const * NodHunterSeeker;

		TypeList<BuildingTypeClass const *> BuildConst;
		TypeList<BuildingTypeClass const *> BuildPower;
		TypeList<BuildingTypeClass const *> BuildRefinery;
		TypeList<BuildingTypeClass const *> BuildBarracks;
		TypeList<BuildingTypeClass const *> BuildTech;
		TypeList<BuildingTypeClass const *> BuildWeapons;

		TypeList<BuildingTypeClass const *> BuildDefense;	// Unused.
		TypeList<BuildingTypeClass const *> BuildPDefense;	// Unused.
		TypeList<BuildingTypeClass const *> BuildAA;		// Unused.
		TypeList<BuildingTypeClass const *> BuildHelipad;	// Unused.

		TypeList<BuildingTypeClass const *> BuildRadar;

		TypeList<BuildingTypeClass const *> ConcreteWalls;

		TypeList<BuildingTypeClass const *> NSGates;
		TypeList<BuildingTypeClass const *> EWGates;

		// Copied to the first two sides. Use the values in SideClass.
		double GDIWallDefense;
		double GDIWallDefenseCoefficient;

		double NodBaseDefenseCoefficient;
		double GDIBaseDefenseCoefficient;

		int ComputerBaseDefenseResponse;

		bool AIDetectDisguise;

		int FireSaleKeepThreshold;		// 0 turns it off.
		int FireSaleStructureWeight;	// How many units a building counts as.

		int MaximumBaseDefenseValue;

		TypeList<UnitTypeClass const *> BaseUnit;

		TypeList<UnitTypeClass const *> HarvesterUnit;

		TypeList<AircraftTypeClass const *> PadAircraft;

		TypeList<AnimTypeClass const *> OnFire;

		TypeList<AnimTypeClass const *> TreeFire;

		AnimTypeClass const * Smoke1;	// Unused.
		AnimTypeClass const * Smoke2;	// Unused.

		AnimTypeClass const * FirestormActiveAnim;
		AnimTypeClass const * FirestormIdleAnim;

		AnimTypeClass const * FirestormAirAnim;
		AnimTypeClass const * FirestormGroundAnim;

		AnimTypeClass const * MoveFlash;

		AnimTypeClass const * BombParachute;
		AnimTypeClass const * Parachute;

		TypeList<AnimTypeClass const *> SplashList;

		AnimTypeClass const * SmallFire;
		AnimTypeClass const * LargeFire;

		InfantryTypeClass const * Paratrooper;	// Unused.

		InfantryTypeClass const * Disguise;

		InfantryTypeClass const * Technician;

		InfantryTypeClass const * Engineer;

		InfantryTypeClass const * Pilot;	// Unused.

		InfantryTypeClass const * Crew;

		WarheadTypeClass const * FlameDamage;

		WarheadTypeClass const * FlameDamage2;

		WarheadTypeClass const * NukeWarhead;

		BulletTypeClass const * NukeProjectile;		// Unused.
		BulletTypeClass const * NukeDown;			// Unused.
		WarheadTypeClass const * EMPulseWarhead;	// Unused.
		BulletTypeClass const * EMPulseProjectile;	// Unused.

		WarheadTypeClass const * C4Warhead;

		WarheadTypeClass const * IonCannonWarhead;

		WarheadTypeClass const * FirestormWarhead;

		WarheadTypeClass const * VeinholeWarhead;

		WarheadTypeClass const * IonStormWarhead;

		TerrainTypeClass const * VeinholeTypeClass;

		ParticleSystemTypeClass const * DefaultLargeGreySmokeSystem;	// Unused.
		ParticleSystemTypeClass const * DefaultSmallGreySmokeSystem;	// Unused.
		ParticleSystemTypeClass const * DefaultSparkSystem;				// Unused.
		ParticleSystemTypeClass const * DefaultLargeRedSmokeSystem;		// Unused.
		ParticleSystemTypeClass const * DefaultSmallRedSmokeSystem;		// Unused.
		ParticleSystemTypeClass const * DefaultDebrisSmokeSystem;		// Unused.
		ParticleSystemTypeClass const * DefaultFireStreamSystem;		// Unused.

		ParticleSystemTypeClass const * DefaultFirestormExplosionSystem;

		ParticleSystemTypeClass const * DefaultTestParticleSystem;		// Unused.
		ParticleSystemTypeClass const * DefaultRepairParticleSystem;	// Unused.

		double MyEffectivenessCoefficientDefault;
		double TargetEffectivenessCoefficientDefault;
		double TargetSpecialThreatCoefficientDefault;
		double TargetStrengthCoefficientDefault;
		double TargetDistanceCoefficientDefault;

		double DumbMyEffectivenessCoefficient;
		double DumbTargetEffectivenessCoefficient;
		double DumbTargetSpecialThreatCoefficient;
		double DumbTargetStrengthCoefficient;
		double DumbTargetDistanceCoefficient;

		double EnemyHouseThreatBonus;

		int HunterSeekerDetonateProximity;	// In leptons.
		int HunterSeekerDescendProximity;	// In leptons.

		// In leptons per frame.
		int HunterSeekerDescentSpeed;
		int HunterSeekerAscentSpeed;
		int HunterSeekerEmergeSpeed;

		/*
		**	This specifies the turbo boost speed for missiles when they are fired upon
		**	aircraft and the weapon is specified as having a turbo boost bonus.
		*/
		double TurboBoost;	// Unused.

		/*
		**	This specifies the average number of minutes between each computer attack.
		*/
		double AttackInterval;	// Unused.

		/*
		**	This specifies the average minutes delay before the computer will begin
		**	its first attack upon the player. The duration is also modified by the
		**	difficulty level.
		*/
		double AttackDelay;

		/*
		**	If the power ratio falls below this percentage, then a power emergency is
		**	in effect. At such times, the computer might decide to sell off some
		**	power hungry buildings in order to alleviate the situation.
		*/
		double PowerEmergencyFraction;	// Unused.

		/*
		**	This specifies the percentage of the base (by building quantity) that should
		**	be composed of airstrips.
		*/
		double AirstripRatio;	// Unused.

		/*
		**	Limit the number of airstrips to this amount.
		*/
		int AirstripLimit;	// Unused.

		/*
		**	This specifies the percentage of the base (by building quantity) that should
		**	be composed of helipads.
		*/
		double HelipadRatio;	// Unused.

		/*
		**	Limit the number of helipads to this amount.
		*/
		int HelipadLimit;	// Unused.

		/*
		**	This specifies the percentage of the base (by building quantity) that should
		**	be composed of Tesla Coils.
		*/
		double TeslaRatio;	// Unused.

		/*
		**	Limit tesla coil production to this maximum.
		*/
		int TeslaLimit;	// Unused.

		/*
		**	This specifies the percentage of the base (by building quantity) that should
		**	be composed of anti-aircraft defense.
		*/
		double AARatio;	// Unused.

		/*
		**	Limit anti-aircraft building quantity to this amount.
		*/
		int AALimit;	// Unused.

		/*
		**	This specifies the percentage of the base (by building quantity) that should
		**	be composed of defensive structures.
		*/
		double DefenseRatio;	// Unused.

		/*
		**	This is the limit to the number of defensive building that can be built.
		*/
		int DefenseLimit;	// Unused.

		/*
		**	This specifies the percentage of the base (by building quantity) that should
		**	be composed of war factories.
		*/
		double WarRatio;	// Unused.

		/*
		**	War factories are limited to this quantity for the computer controlled player.
		*/
		int WarLimit;	// Unused.

		/*
		**	This specifies the percentage of the base (by building quantity) that should
		**	be composed of infantry producing structures.
		*/
		double BarracksRatio;	// Unused.

		/*
		**	No more than this many barracks can be built.
		*/
		int BarracksLimit;	// Unused.

		/*
		**	Refinery building is limited to this many refineries.
		*/
		int RefineryLimit;	// Unused.

		/*
		**	This specifies the percentage of the base (by building quantity) that should
		**	be composed of refineries.
		*/
		double RefineryRatio;	// Unused.

		/*
		**	The computer is limited in the size of the base it can build. It is limited to the
		**	size of the largest human opponent base plus this surplus count.
		*/
		int BaseSizeAdd;	// Unused.

		/*
		**	If the power surplus is less than this amount, then the computer will
		**	build power plants.
		*/
		int PowerSurplus;	// Unused.

		/*
		**	The computer will build infantry if their cash reserve is greater than this amount.
		*/
		int InfantryReserve;	// Unused.

		/*
		**	This factor is multiplied by the number of buildings in the computer's base and infantry
		**	are always built until it matches that number.
		*/
		int InfantryBaseMult;	// Unused.

		/*
		**	Solo play has money crate amount fixed according to this rule value.
		*/
		int SoloCrateMoney;

		int CrateMoneyBonus;

		bool IsArmorCrateStacking;
		bool IsFirepowerCrateStacking;

		bool IsArmorCrateStackingAdditive;
		bool IsFirepowerCrateStackingAdditive;

		int TreeStrength;

		/*
		**	If a unit type is specified here, then the unit crate will generate
		**	a unit of this type (always).
		*/
		UnitTypeClass const * UnitCrateType;

		/*
		**	This is the time to delay between patrol-to-waypoint target scanning.
		*/
		double PatrolTime;

		/*
		**	This is the time interval that checking to create teams will span. The
		**	smaller this number, the more often checking for team creation will occur.
		*/
		// This list and the ones up to FillEarliestTeamProbability have one value per difficulty of
		// the AI player. DIFF_EASY (the first value) is the strongest AI.
		TypeList<int> TeamDelays;

		// In frames.
		TypeList<int> AIHateDelays;

		int DissolveUnfilledTeamDelay;	// In frames. Not used in the campaign.

		TypeList<int> AIIonCannonConYardValue;
		TypeList<int> AIIonCannonWarFactoryValue;
		TypeList<int> AIIonCannonPowerValue;
		TypeList<int> AIIonCannonEngineerValue;
		TypeList<int> AIIonCannonThiefValue;
		TypeList<int> AIIonCannonHarvesterValue;
		TypeList<int> AIIonCannonMCVValue;
		TypeList<int> AIIonCannonAPCValue;
		TypeList<int> AIIonCannonBaseDefenseValue;
		TypeList<int> AIIonCannonPlugValue;
		TypeList<int> AIIonCannonHelipadValue;
		TypeList<int> AIIonCannonTempleValue;

		int AIAlternateProductionCreditCutoff;

		// Additional credits in percent.
		TypeList<int> MultiplayerAICreditMultipliers;

		TypeList<int> MinimumAIDefensiveTeams;
		TypeList<int> MaximumAIDefensiveTeams;

		TypeList<int> TotalAITeamCap;

		double AIUseTurbineUpgradeChance;	// 0 to 1.

		TypeList<int> FillEarliestTeamProbability;

		/*
		**	This is the arbitrary delay to make all cloaking objects remain uncloaked
		**	before having it recloak.
		*/
		double CloakDelay;

		/*
		**	This is an overall game apparent speed bias to use for object
		**	movement purposes.
		*/
		double GameSpeedBias;

		/*
		**	If a potential target is close to the base then increase
		**	the likelyhood of attacking it by this bias factor.
		*/
		double NervousBias;	// Unused.

		/*
		**	When an explosive object explodes, the damage will spread out
		**	by this factor. The value represents the number of cells radius
		**	that the damage will spread for every 100 points of raw damage at
		**	the explosion center point.
		*/
		double ExplosionSpread;	// A larger value makes the radius smaller.

		/*
		**	For weapons specially marked to check for nearby friendly buildings
		**	when scanning for good targets, this indicates the scan radius. Such
		**	weapons will supress firing on enemies if they are in close proximity
		**	to allied buildings.
		*/
		LEPTON SupressRadius;

		/*
		**	This is the maximum number of IQ settings available. The human player is
		**	presumed to be at IQ level zero.
		*/
		int MaxIQ;

		/*
		**	The IQ level at which super weapons will be automatically fired by the computer.
		*/
		int IQSuperWeapons;

		/*
		**	The IQ level at which production is automatically controlled by the computer.
		*/
		int IQProduction;

		/*
		**	The IQ level at which newly produced units start out in guard area mode instead
		**	of normal guard mode.
		*/
		int IQGuardArea;

		/*
		**	The IQ level at which the computer will be able to decide what gets repaired
		**	or sold.
		*/
		int IQRepairSell;

		/*
		**	At this IQ level or higher, a unit is allowed to automatically try to crush
		**	an atagonist if possible.
		*/
		int IQCrush;

		/*
		**	The unit/infantry will try to scatter if an incoming threat
		**	is detected.
		*/
		int IQScatter;

		/*
		**	Tech level at which the computer will scan the contents of a transport
		**	in order to pick the best target to fire upon.
		*/
		int IQContentScan;

		/*
		**	Aircraft replacement production occurs at this IQ level or higher.
		*/
		int IQAircraft;	// Unused.

		/*
		**	Checks for and replaces lost harvesters.
		*/
		int IQHarvester;

		/*
		**	Is allowed to sell a structure being damaged.
		*/
		int IQSellBack;	// Compared with the tech level of the house.

		int AIBaseSpacing;	// In cells.

		int AINavalYardAdjacency;	// In cells.

		int AINavalYardMinimumWater;	// In cells.


		/*
		**	The silver and wood crates in solo play will have these powerups.
		*/
		CrateType SilverCrate;
		CrateType WoodCrate;

		CrateType WaterCrate;

		/*
		**	This specifies the minimum number of crates to place on the map in spite
		**	of the number of actual human players.
		*/
		int CrateMinimum;

		/*
		**	This specifies the crate maximum quantity to use.
		*/
		int CrateMaximum;

		/*
		**	Landing zone maximum alternate zone scan radius.
		*/
		LEPTON LZScanRadius;

		AnimTypeClass const * FlareAnim;

		/*
		**	Multiplayer default settings.
		*/
		int MPMoney;
		int MPMaxMoney;
		int MPUnitCount;
		int MPBuildLevel;

		/*
		**	Drop zone reveal radius.
		*/
		LEPTON DropZoneRadius;

		/*
		**	This is the delay that multiplayer messages will remain on the screen.
		*/
		double MessageDelay;

		/*
		**	Savour delay between when scenario detects end and the actual
		**	end of the play.
		*/
		double SavourDelay;

		/*
		**	This is the maximum number of multiplayers allowed.
		*/
		int MaxPlayers;

		/*
		**	This is the delay between 'panic attacks' when the computer's base is under
		**	attack. This delay gives the previously assigned units a chance to affect the
		**	attacker before the computer sends more.
		*/
		double BaseDefenseDelay;

		/*
		**	These values control the team suspension logic for dealing with immedate base threats.
		**	When the base is attacked, all teams with less than the specified priority will be
		**	temporarily put on hold for the number of minutes specified.
		*/
		int SuspendPriority;
		double SuspendDelay;

		/*
		**	This serves as the fraction of a building's original cost that is converted
		**	into survivors (of some fashion). There are rounding and other marginal
		**	fudge effects, but this value is the greatest control over the survivor rate.
		*/
		double SurvivorFraction;

		int SurvivorDivisor;	// Credits per survivor.

		/*
		**	This is the aircraft reload rate expressed in minutes per ammo load.
		*/
		double ReloadRate;

		/*
		**	The average time (in minutes) between the computer autocreating a team
		**	from the team's autocreate list.
		*/
		double AutocreateTime;

		/*
		**	Build up time for buildings (minutes).
		*/
		double BuildupTime;

		int HarvesterLoadRate;		// Frames per stage.
		double HarvesterDumpRate;	// In minutes.

		/*
		**	This is the amount of damage done by the atom bomb in solo missions. The
		**	damage done during multiplay will be 1/5th this value.
		*/
		int AtomDamage;

		/*
		**	This array controls the difficulty affects on the game. There is one
		**	difficulty class object for each difficulty level.
		*/
		DifficultyClass Diff[DIFF_COUNT];

		/*
		 * The time quake will do this percentage of damage to all units and buildings
		 * in the game. The number is expressed as a floating point percentage.
		 */
		double QuakeDamagePercent = 0.0;	// Unused.

		/*
		**	Percentage chance that a time quake will occur with each chronoshift use.
		*/
		double QuakeChance = 0.0;	// Unused.

		/*
		**	Ore (Tiberium) growth rate. The value is the number of minutes between
		**	growth steps.
		*/
		double GrowthRate;	// Unused.

		/*
		**	This specifies the number of minutes between each shroud regrowth process.
		*/
		double ShroudRate;

		double FogRate;	// In minutes. 0 turns it off.

		double IceGrowthRate;	// In minutes. 0 turns it off.

		double VeinGrowthRate;	// Unused.

		int IceSolidifyDelay;	// In frames.

		double AmbientLightChangeRate;	// In minutes. 0 turns it off.
		double AmbientLightChangeStep;	// 1 is 100%.

		/*
		**	This is the average minutes between each generation of a random crate
		**	to be placed on the map if generating of random crates is indicated.
		*/
		double CrateTime;

		/*
		**	This specifies the number of minutes remaining before that if the mission timer
		**	gets to this level or below, it will be displayed in red.
		*/
		double TimerWarning;

		/*
		**	This specifies the minutes of delay between recharges for these
		**	special weapon types.
		*/
		double NukeTime;		// Unused.
		double EMPulseTime;		// Unused.
		double IonCannonTime;	// Unused.
		double FirestormTime;	// Unused.

		/*
		**	Other miscellaneous delay times.
		*/
		double SpeakDelay;

		// In minutes.
		double HarvesterUnderAttackThrottleTime;
		double DamageDelay;

		/*
		**	This is the gravity constant used to control the arcing and descent of ballistic
		**	object such as grenades and artillery.
		*/
		int Gravity;

		// For every step of this height, the sight range increases by 10%.
		LEPTON LeptonsPerSightIncrease;

		/*
		**	The speed at which a projectile that travels at or slower will cause
		**	objects in the target location to scatter. This simulates the ability
		**	of targets to run for cover if the projectile gives them enough time
		**	to react.
		*/
		MPHType Incoming;

		/*
		**	Minimum and maximum damage allowed per shot.
		*/
		int MinDamage;
		int MaxDamage;

		// For warheads without a value of their own.
		bool IsBuildingDamagePerCell;

		/*
		 * This is the rate of repair for units and buildings. The rate is the
		 * number of strength points repaired per repair clock tick. The cost of
		 * repair is the (floating point) fractional cost to repair the object based
		 * on the full price of the object. Example; a value of 50% means that to
		 * repair the object from 1 damage point to full strength would cost 50% of
		 * the cost to build it from scratch.
		 */
		int RepairStep;
		double RepairPercent;
		int IRepairStep;

		/*
		**	This is the rate that objects with self healing will heal. They will repair a bit
		**	every 'this' number of minutes.
		*/
		double RepairRate;
		double URepairRate;
		double IRepairRate;

		int SelfHealStep;
		double SelfHealRate;	// In minutes. If this is negative, RepairRate is used.
		double SelfHealCap;		// Health from 0 to 1. If this is negative, ConditionYellow is used.

		/*
		 * These floating point values are used to determine the status (health bar
		 * color) of the game objects. Objects in the 'yellow' are in a cautionary
		 * state. Object in the 'red' are in a danger state.
		 */
		double ConditionGreen;
		double ConditionYellow;
		double ConditionRed;

		/*
		**	Average number of minutes between infantry random idle animations.
		*/
		double RandomAnimateTime;

		/*
		**	Close enough distance that is used to determine if the object should
		**	stop movement when blocked. If the distance to the desired destination
		**	is equal to this distance or less, but the path is blocked, then consider
		**	the object to have gotten "close enough" to the destination to stop.
		*/
		LEPTON CloseEnoughDistance;

		/*
		**	Stray distance to group team members within. The larger the distance,
		**	the looser the teams will move.
		*/
		LEPTON StrayDistance;

		/*
		**	If a vehicle is closer than this range to a target that it can crush
		**	by driving over it, then it will try to drive over it instead of firing
		**	upon it. The larger the value, the greater the 'bigfoot crush syndrome' is
		**	has.
		*/
		LEPTON CrushDistance;

		/*
		**	For area effect crate bonus items will affect all objects within this radius.
		*/
		LEPTON CrateRadius;

		/*
		**	Maximum scatter distances for homing and non-homing projectiles.
		*/
		LEPTON HomingScatter;
		LEPTON BallisticScatter;

		/*
		**	This is the refund percentage when selling off buildings and units
		**	on the repair pad (service depot).
		*/
		double RefundPercent;

		/*
		**	The strength of bridges is held here. By corollary, the strength of the
		**	demolition charge carried by Tanya is equal to this value as well.
		*/
		int BridgeStrength;

		/*
		**	This is the overall build speed bias. Multiply this value by the normal build
		**	delay to get the effective build delay.
		*/
		double BuildSpeedBias;

		/*
		**	This is the delay between the time a C4 bomb is planted and the time it will
		**	explode. The longer the delay, the greater safety margin for a demolitioner
		**	type. The short the delay, the less time the victim has to sell the building
		**	off.
		*/
		double C4Delay;

		/*
		**	The computer will only repair a structure if it has spare money greater than this
		**	amount. The thinking is that this will prevent the computer from frittering away
		**	all it's cash on repairing and thus leaving nothing for production of defenses.
		*/
		int RepairThreshhold;

		/*
		**	This is the delay (in minutes) between retries of a failed path. The longer the
		**	delay the faster the system, but the longer the units take to react to a blocked
		**	terrain event.
		*/
		double PathDelay;

		int BlockagePathDelay;	// In frames. PathDelay is in minutes.

		/*
		**	This is the special (debug version only) movie recorder timeout value. Each second
		**	results in about 2-3 megabytes.
		*/
		double MovieTime;

		/*
		**	These are the Tiberium scan distances. The short range scan is used to determine if the
		**	current field has been exhausted. The long range scan is used when finding a Tiberium
		**	field to harvest. Keep these ranges as small as possible.
		*/
		LEPTON TiberiumShortScan;
		LEPTON TiberiumLongScan;

		int LightningFrequency;	// Chance per frame, from 0 to 1000.

		int LightningRandomness;	// Percent chance of a random cell instead of a target.

		int LightningDamage;

		int LightningDuration;	// Unused.

		int LightningDeferment;	// Seconds of warning before the ion storm.

		int CollapseChance;	// In percent.

		int WeedCapacity;

		int ExtraUnitLight;
		int ExtraInfantryLight;
		int ExtraAircraftLight;

		/*
		**	Is the computer paranoid? If so, then it will band together with other computer
		**	paranoid players when the situation looks rough.
		*/
		bool IsComputerParanoid;

		/*
		**	Should helicopters shuffle their position between firing on their
		**	target?
		*/
		bool IsCurleyShuffle;

		bool IsMultiMCV;	// Construction yards ignore which country built them.

		bool IsRecheckPrerequisites;

		bool IsBlendedFog;

		/*
		**	If the computer players will go to easy mode if there is more
		**	than one human player, this flag will be true.
		*/
		bool IsCompEasyBonus;

		/*
		**	If fine control of difficulty settings is desired, then set this value to true.
		**	Fine control allows 5 settings. The coarse control only allows three settings.
		*/
		bool IsFineDifficulty;	// Unused.

		/*
		**	If the harvester is to explode more violently than normal
		**	if it is carrying cargo, then this flag will be true.
		*/
		bool IsExplosiveHarvester;

		/*
		**	Show the health bar on the enemy units?
		*/
		bool IsHealthBar;

		/*
		**	If the base is to be revealed to a new ally, then this
		**	flag will be true.
		*/
		bool IsAllyReveal;

		/*
		**	Can the helipad (and airfield) be purchased separately from the associated
		**	aircraft.
		*/
		bool IsSeparate;

		/*
		**	Give target cursor for trees? Doing this will make targetting of trees easier.
		*/
		bool IsTreeTarget;

		/*
		**	Should civilan buildings and civilians display their true name rather than
		**	the generic "Civilian Building" and "Civilain"?
		*/
		bool IsNamed;	// Unused.

		/*
		**	Should player controlled vehicles automatically try to crush nearby infantry
		**	instead of required the player to manually direct them to crush.
		*/
		bool IsAutoCrush;

		/*
		**	Should the player controlled buildings and units automatically return fire when
		**	fired upon?
		*/
		bool IsSmartDefense;

		/*
		**	Should player controlled units try to scatter more easily in order to
		**	avoid damage or threats?
		*/
		bool IsScatter;

		bool IsRevealByHeight;

		bool IsShroudedSubteranneanMovesAllowed;

		bool IsShroudGrow;

		/*
		**	Multiplayer default settings.
		*/
		bool IsMPShadowGrow;	// Unused.
		bool IsMPBasesOn;
		bool IsMPTiberiumGrow;	// Unused.
		bool IsMPCrates;
		bool IsMPAIPlayers;	// Unused.
		bool IsMPCaptureTheFlag;
		bool IsMPBridgeDestruction;

		bool IsMPBuildOffAllyAnyStructure;	// If this is false, only construction yards count.

		// Copied to the second side. Use the value in SideClass.
		bool NodAIBuildsWalls;
		bool AIBuildsWalls;

		bool UseMinDefenseRule;

		AnimTypeClass const * EMPulseSparkles;

		AnimTypeClass const * WebbedInfantry;

		int JumpjetCloakDetectionRadius;	// In cells.

		int DropPodInfantryMinimum;
		int DropPodInfantryMaximum;

		unsigned int TalkBubbleTime;	// In frames.

		TypeList<int> PrerequisiteGDIFactory;
		TypeList<int> PrerequisiteNodFactory;

		float EngineerCaptureLevel;	// Health from 0 to 1. Above it, the engineer only damages the building.

		float EngineerDamage;	// Unused.

		VocType UpgradeVeteranSound;
		VocType UpgradeEliteSound;

		VoxType VoxUnitPromoted;

		int VeteranFlashTimer;
		int EliteFlashTimer;

		int ComesNearWaypointDistance;	// In leptons.

		bool IsCellTagsIgnoreStealth;

		bool IsAIRepairBaseNodes;	// Only used in the campaign.

		// Determines how many harvesters the AI builds for each refinery on different difficulty levels.
		TypeList<int> AIHarvestersPerRefinery;

		// Determines whether the AI is limited to one harvester in singleplayer scenarios, like in original Tiberian Sun.
		bool IsAIOneHarvesterInSingleplayer;

		GroundType Ground[LAND_COUNT];

		PowerupStruct CratePowerups[CRATE_COUNT];

		MissionControlClass MissionControl[MISSION_COUNT];
};
