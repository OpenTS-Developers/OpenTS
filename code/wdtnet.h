/*******************************************************************************
 *                                O P E N  T S
 *******************************************************************************
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright 2026 OpenTS contributors
 *
 * See LICENSE.md for applicable additional terms and warranty disclaimers.
 ******************************************************************************/

#pragma once

#include "audio/audiohandle.h"
#include "data.h"
#include "msanim.h"
#include "msengine.h"

class MSFont;
class MSAnimEntry;
class MSSfxEntry;
class INIClass;
struct GameOptionsType;
template<class T> class DynamicVectorClass;

#define MAX_WDT_TERRITORIES 100

void WDT_Game_Option_Append_Comma(char *str, int len);

class WDTTerritory {
	public:
		WDTTerritory(void);
		~WDTTerritory(void);

		bool operator==(const WDTTerritory &that) const { return(Index == that.Index); }
		bool operator!=(const WDTTerritory &that) const { return(Index != that.Index); }

		GameOptionsType *Get_Game_Options(void);

		char *To_String(void);

	public:
		int Index;

		unsigned short Seed;	// 0 for a random seed.

		unsigned char UnitCount;

		unsigned char TechLevel;

		unsigned short StartingCredits;

		// The size is a step from 0 to 3, not a number of cells.
		unsigned char Width;
		unsigned char Height;

		unsigned char NumPlayers;

		unsigned char Veinholes;

		unsigned char Biome;

		unsigned char Time;

		// These limits and defaults are from 0 to 100.
		unsigned char CliffsMin;
		unsigned char CliffsMax;
		unsigned char CliffsDefault;

		unsigned char AccessibilityMin;
		unsigned char AccessibilityMax;
		unsigned char AccessibilityDefault;

		unsigned char HillsMin;
		unsigned char HillsMax;
		unsigned char HillsDefault;

		unsigned char WaterMin;
		unsigned char WaterMax;
		unsigned char WaterDefault;

		unsigned char TiberiumAmountMin;
		unsigned char TiberiumAmountMax;
		unsigned char TiberiumAmountDefault;

		unsigned char TiberiumFieldsMin;
		unsigned char TiberiumFieldsMax;
		unsigned char TiberiumFieldsDefault;

		unsigned char VegetationMin;
		unsigned char VegetationMax;
		unsigned char VegetationDefault;

		unsigned char CitiesMin;
		unsigned char CitiesMax;
		unsigned char CitiesDefault;
		union {
			struct {
				unsigned int TimeTransitions : 1;

				unsigned int TiberiumCreatures : 1;

				unsigned int AlliesAllowed : 1;

				unsigned int HarvTruce : 1;

				unsigned int Bases : 1;

				unsigned int MCVRedeploy : 1;

				unsigned int FogOfWar : 1;

				unsigned int BridgeDestruction : 1;

				unsigned int Goodies : 1;

				unsigned int BlueTiberium : 1;

				unsigned int ShortGame : 1;

				unsigned int CrapEngineer : 1;
			};

			// The bits above in one value. GameOption::Bitmask uses them.
			unsigned int Booleans;
		};
		// 1 if the players may change the setting. The first bits are the same as in Booleans.
		union {
			struct {
				unsigned int UserModTimeTransitions : 1;
				unsigned int UserModTiberiumCreatures : 1;
				unsigned int UserModAlliances : 1;
				unsigned int UserModHarvesterTruce : 1;
				unsigned int UserModBases : 1;
				unsigned int UserModMCVRedeploy : 1;
				unsigned int UserModFogOfWar : 1;
				unsigned int UserModBridgeDestruction : 1;
				unsigned int UserModCrates : 1;
				unsigned int UserModBlueTiberium : 1;
				unsigned int UserModShortGame : 1;
				unsigned int UserModCrapEngineer : 1;
				unsigned int UserModBiome : 1;
				unsigned int UserModTime : 1;
				unsigned int UserModNumPlayers : 1;
				unsigned int UserModUnitCount : 1;
				unsigned int UserModTechLevel : 1;
				unsigned int UserModCredits : 1;
				unsigned int UserModCliffs : 1;
				unsigned int UserModAccessability : 1;
				unsigned int UserModHills : 1;
				unsigned int UserModTiberiumAmount : 1;
				unsigned int UserModTiberiumFields : 1;
				unsigned int UserModWater : 1;
				unsigned int UserModVegetation : 1;
				unsigned int UserModCities : 1;
				unsigned int UserModWidth : 1;
				unsigned int UserModHeight : 1;
				unsigned int UserModSeed : 1;
				unsigned int UserModVeinholeMonsters : 1;
			};

			unsigned int UserModBooleans;
		};
};

enum {
	MIN_TERRITORY_DATA_SIZE = size_of(WDTTerritory, Seed)
							+ size_of(WDTTerritory, UnitCount)
							+ size_of(WDTTerritory, TechLevel)
							+ size_of(WDTTerritory, StartingCredits)
							+ size_of(WDTTerritory, Biome)
							+ size_of(WDTTerritory, Time)
							+ size_of(WDTTerritory, Width)
							+ size_of(WDTTerritory, Height)
							+ size_of(WDTTerritory, NumPlayers)
							+ size_of(WDTTerritory, Veinholes)
							+ size_of(WDTTerritory, CliffsDefault)
							+ size_of(WDTTerritory, AccessibilityDefault)
							+ size_of(WDTTerritory, HillsDefault)
							+ size_of(WDTTerritory, TiberiumAmountDefault)
							+ size_of(WDTTerritory, TiberiumFieldsDefault)
							+ size_of(WDTTerritory, WaterDefault)
							+ size_of(WDTTerritory, VegetationDefault)
							+ size_of(WDTTerritory, CitiesDefault)
							+ size_of(WDTTerritory, Booleans)
							+ size_of(WDTTerritory, UserModBooleans),
};

class WDTState {
	public:
		WDTState(void);
		WDTState(void *data);
		~WDTState(void);

		bool Has_Owner_History(void);
		bool Is_Previous_Cycle(void);

		bool Create_History(void *data, int size);
		bool Create_Territories(void *data, int size);

		char *To_String(void);

		enum State {
			UNASSIGNED = -1,
			CONTESTED,
			GDI,
			NOD,
		};

	public:
		char *ShortDesc;

		char *LongDesc;

		char *WebURL;

		unsigned char MapID;

		unsigned int CycleID;

		unsigned int CycleLength;	// In ticks.

		unsigned int NumTerritories;

		unsigned int NumTicks;	// The current tick is the last one.

		unsigned int TickTime;	// In seconds.

		DynamicVectorClass<WDTTerritory *> Territories;

		unsigned char **OwnerHistory;	// A State value for each tick and territory.

		bool IsPreviousCycle;	// If this is set, Territories is empty.
};


namespace WorldDominationTour
{
	enum Outcome {
		OUTCOME_WIN,
		OUTCOME_LOSE,
		OUTCOME_DRAW,
		OUTCOME_COUNT
	};

	class State {
		public:
			enum TerritoryState {
				UNASSIGNED,
				DISPUTED,
				GDI,
				NOD,
			};

			State(void);
			~State(void);
			State(WDTState * state, unsigned int tick);
			State(State const & that);
			State & operator=(State const & that);
			bool operator==(State const & that);
			TerritoryState Get_Territory_State(unsigned int terr);
			int Count_Owned_Territories(int player_faction);	// 2 is GDI, 3 is Nod.
		public:
			WDTState *TourState;

			unsigned char *Owners;	// Belongs to TourState. NULL if the tick is not valid.
	};

	class History {
		public:
			History(WDTState * state);
			~History(void);

			bool Is_Tick_Valid(unsigned int tick);
			State Get_State(unsigned int tick);

		public:
			WDTState *TourState;
	};

	class Conflict {
		public:
			Conflict(WDTTerritory * terr = NULL);
			Conflict(Conflict const & that);
			~Conflict(void);
			Conflict & operator=(Conflict const & that);
			bool operator==(Conflict const & that) const;

			bool Is_Territory_Set(void) const;
			int Get_Territory_Index(void) const;

			void Init_Game_Options(void);
			void Deinit_Game_Options(void);
			void Process_Game_Options(char * str, int len);

			bool operator!=(Conflict const & that) const { return(!(*this == that)); }

		public:
			WDTTerritory * Territory;
	};

	typedef DynamicVectorClass<Conflict> CONFLICT_LIST;

	class CampaignProperties {
		public:
			CampaignProperties(WDTState * state);
			CampaignProperties(CampaignProperties const & that);
			~CampaignProperties(void);

			bool operator==(CampaignProperties const & that) const;
			CampaignProperties & operator = (CampaignProperties const & that);

			int Get_Cycle_ID(void) const;
			int Get_Layout(void) const;
			int Get_Map_ID(void) const;
			int Get_Current_Tick(void) const;
			const char * Get_Short_Desc(void) const;
			const char * Get_Long_Desc(void) const;
			const char * Get_Web_URL(void) const;

			WDTState *TourState;
	};

	class Campaign {
		public:
			Campaign(char const *name, CampaignProperties const &props);
			~Campaign(void);

			bool Is_Different_Cycle(void);
			bool Is_Different(void);
			void Write_INI(void);
			void Reset_INI(void);
			void Load_INI(INIClass & ini);
			Conflict * FindConflict(int index);
			void Set_Faction(int faction);
			CampaignProperties & Get_Campaign_Properties(void) { return(Properties); }

		public:
			CampaignProperties Properties;

			bool IsContinued;	// False if WDTHist.INI has another cycle.

			History CycleHistory;

			DynamicVectorClass<Conflict> Conflicts;

			int CycleID;

			int PreviousTick;	// The last tick that the player has seen.

			int PlayerFaction;	// 2 is GDI, 3 is Nod.

			char Name[64];
	};

	class Territory {

		public:
			Territory(int id, const char * fname, INIClass const & ini, const char * name, int side, MSEngine & engine, ConvertClass * drawer, MS_ANIM_LIST * anims, Point2D const & pos);
			~Territory(void);
			void Set_Owner_State(int state, MSEngine & engine, bool wait);
			void Set_Highlight(bool active, MSEngine & engine);
			void Set_Target_Anim(MSAnim * anim);
			MSAnim * Remove_Target_Anim(void);
		public:
			int ID;

			char Name[64];

			char Description[128];

			Point2D Target;

			MSOverlayAnim *OwnerAnim;

			MSOverlayAnim *HighlightAnim;

			MSAnim *TargetAnim;
	};

	typedef DynamicVectorClass<Territory *> TERR_LIST;

	class Map {
		public:
			Map(int id);
			virtual ~Map(void);
			void Add_Territory(const char * fname, INIClass const & ini, const char * name, int side, MSEngine & engine, ConvertClass * drawer, MS_ANIM_LIST * anims, Point2D const & pos);

		public:
			int ID;

			TERR_LIST Territories;
	};

	class Centroid {
		public:
			Centroid(void);
			Centroid const & operator+=(Point2D const & pt);
			Point2D Center_Point(void) const;
			bool operator==(Centroid const & that) const;
			bool operator!=(Centroid const & that) const { return(!(*this == that)); }

		public:
			Point2D Position;

			int Count;
	};

	typedef VectorClass<Centroid> CENTROID_LIST;

	enum GameOptionEnum {
		WDT_GAME_OPT_PRIORITY,	// First in the summary.
		WDT_GAME_OPT_NORMAL,	// After the others in the summary.
		WDT_GAME_OPT_USER_MOD,	// Not in the summary.
	};

	enum GameOptionRangeEnum {
		WDT_GAME_OPT_RANGE_VERY_LOW,
		WDT_GAME_OPT_RANGE_LOW,
		WDT_GAME_OPT_RANGE_HIGH,
		WDT_GAME_OPT_RANGE_VERY_HIGH,
		WDT_GAME_OPT_RANGE_MIDDLE,
	};

	class GameOption {
		public:
			GameOption(unsigned int bitmask) :
				Bitmask(bitmask)
			{
			}

			virtual ~GameOption(void);
			virtual int Get_Display_Priority(const WDTTerritory * territory) = 0;
			virtual void Get_String(const WDTTerritory * territory, char * str, int len) = 0;
			bool Is_User_Modifiable(const WDTTerritory * territory);

		public:
			unsigned int Bitmask;	// The bit in WDTTerritory::Booleans and UserModBooleans.
	};

	class RangedGameOption : public GameOption {
		public:
			RangedGameOption(unsigned int bitmask, unsigned int offset, unsigned int string, unsigned int range0, unsigned int range1, unsigned int range2, unsigned int range3) :
				GameOption(bitmask),
				Offset(offset),
				StringID(string),
				Range0(range0),
				Range1(range1),
				Range2(range2),
				Range3(range3)
			{
			}
			virtual int Get_Display_Priority(const WDTTerritory * territory) override;
			virtual void Get_String(const WDTTerritory * territory, char * str, int len) override;
			virtual int Get_In_Range_Of(const WDTTerritory * territory) = 0;
			int In_Range_Of(unsigned int number);

		public:
			unsigned int Offset;	// Of the value in WDTTerritory.

			unsigned int StringID;	// The first of five, in the order of GameOptionRangeEnum.

			unsigned int Range0;
			unsigned int Range1;
			unsigned int Range2;
			unsigned int Range3;
	};

	template<typename T>
	class RangedGameOptionT : public RangedGameOption {
		public:
			RangedGameOptionT(unsigned int bitmask, unsigned int offset, unsigned int string, unsigned int range0, unsigned int range1, unsigned int range2, unsigned int range3) :
				RangedGameOption(bitmask, offset, string, range0, range1, range2, range3)
			{
			}
			virtual int Get_In_Range_Of(const WDTTerritory * territory) override
			{
				T *ptr = (T *)((unsigned char *)territory + Offset);
				return(RangedGameOption::In_Range_Of(*ptr));
			}

	};

	class FlagGameOption : public GameOption {
		public:
			FlagGameOption(unsigned int bitmask, unsigned int off_string, unsigned int off_value, unsigned int on_string, unsigned int on_value) :
				GameOption(bitmask),
				OffValue(off_value),
				OnValue(on_value),
				OffString(off_string),
				OnString(on_string)
			{
			}
			virtual int Get_Display_Priority(const WDTTerritory * territory) override;
			virtual void Get_String(const WDTTerritory * territory, char * str, int len) override;

		public:
			unsigned int OffValue;
			unsigned int OnValue;

			unsigned int OffString;
			unsigned int OnString;
	};

	class NumberOfPlayersGameOption : public GameOption {
		public:
			NumberOfPlayersGameOption(unsigned int bitmask) :
				GameOption(bitmask)
			{
			}
			virtual int Get_Display_Priority(const WDTTerritory * territory) override;
			virtual void Get_String(const WDTTerritory * territory, char * str, int len) override;

	};

	class MapSizeGameOption : public GameOption {
		public:
			MapSizeGameOption(unsigned int bitmask) :
				GameOption(bitmask)
			{
			}
			virtual int Get_Display_Priority(const WDTTerritory * territory) override;
			virtual void Get_String(const WDTTerritory * territory, char * str, int len) override;
	};

	template<typename T>
	class ValueGameOption : public GameOption {
		public:
			ValueGameOption(unsigned int bitmask, unsigned int fallback, unsigned int offset, unsigned int string) :
				GameOption(bitmask),
				Fallback(fallback),
				Offset(offset),
				StringID(string)
			{
			}

			virtual int Get_Display_Priority(const WDTTerritory * territory) override
			{
				if (Is_User_Modifiable(territory)) {
					return(WDT_GAME_OPT_USER_MOD);
				}
				return(Fallback);
			}

			virtual void Get_String(const WDTTerritory * territory, char * str, int len) override
			{
				char buffer[256];

				WDT_Game_Option_Append_Comma(str, len);
				T *ptr = (T *)((unsigned char *)territory + Offset);
				sprintf(buffer, Fetch_String(StringID), *ptr);
				strncat(str, buffer, len);
			}

		public:
			unsigned int Fallback;	// The priority if the players can't change the option.

			unsigned int Offset;

			unsigned int StringID;
	};

	typedef DynamicVectorClass<unsigned int> VOICEINDEX_LIST;

	class Voices
	{
		public:
			class Anim : public MSAnim {
				public:
					Anim(Voices *voices);
					virtual ~Anim(void) override;

					virtual void Set_Active(bool active) override;
					virtual void Pause(void) override;
					virtual void Resume(void) override;
					virtual bool Advance(Surface * surface, Rect & rect) override;
					virtual void Redraw(Surface * surface, Rect const * rect=NULL) override;
					virtual Rect Get_Rect(void) const override;
					virtual bool Has_Finished(void) const override;
					virtual void Restore(Rect const & rect) override;

				public:
					Voices * VoicePlayer;
			};

			class Sample {
				public:
					Sample(const char * name, int volume = 255);
					~Sample(void);

					bool Playing(void) const;
					void Start(void);
					void Stop(void);

				public:
					int Volume;

					AudioHandle SoundHandle;

					void * File;

					bool Allocated;	// File was loaded from the disk and has to be deleted.
			};

			struct VoiceCategory {
				public:
					VoiceCategory(void);
					void Set_Name(const char *name);
					bool Pick_Standard_Sound(int side, Outcome outcome, char * buffer, int bufsize);
					bool Pick_Emphasis_Sound(int side, Outcome outcome, char * buffer, int bufsize);
					void Read(INIClass const & ini, const char * section, int side);
					void Read_Voiceover(INIClass const & ini, const char * section, int side, Outcome outcome, const char * outcome_string);

				public:
					char Name[16];

					// The second index is 1 for the emphasis voices.
					VOICEINDEX_LIST VoiceIndexes[OUTCOME_COUNT][2];
			};

			enum VoiceCategoryType {
				VOICECAT_OLD_CYCLE,
				VOICECAT_HISTORY,
				VOICECAT_STATUS,
				VOICECAT_TERRITORY,
				VOICECAT_GAME,
				VOICECAT_EVACUATE,
				VOICECAT_COUNT
			};

			enum StandaloneVoiceType {
				VOICE_STARTUP,
				VOICE_TERRITORY_SELECT,
				VOICE_COUNT
			};

			Voices(void) {}
			Voices(int side);
			~Voices(void);

			void Init(INIClass const & ini, const char * section);
			void Init_Standalone(INIClass const & ini, const char * section, StandaloneVoiceType voice, const char * voice_name);
			bool Pick_Standard_Voice(VoiceCategoryType category, Outcome outcome, char * buffer, int);
			bool Pick_Emphasis_Voice(VoiceCategoryType category, Outcome outcome, char * buffer, int);
			bool Pick_Standalone_Voice(StandaloneVoiceType voice, char * buffer, int);

			void Queue(VoiceCategoryType category, Outcome outcome, bool emphasis, bool count_queued, int delay);
			void Queue(StandaloneVoiceType voice, bool count_queued, int delay);
			void Advance(void);
			void Discard(void);
			void Cleanup(void);
			bool Playing(void);

		public:
			int Side;	// 3 is Nod.

			VoiceCategory VoiceCategories[VOICECAT_COUNT];

			VOICEINDEX_LIST StandaloneVoices[VOICE_COUNT];

			CDTimerClass<SystemTimerClass> Timer;

			bool IsIdle;

			int QueuedSampleCount;	// These first samples stay in the queue when another voice is added.

			DynamicVectorClass<Sample *> QueuedSamples;
	};

	class Selection : public MSEngine {
		typedef DynamicVectorClass<MSSfxEntry *> SFX_LIST;

		public:
			Selection(Campaign *campaign, bool vq_anim);
			~Selection(void) override;

			void Set_Long_Description(void);
			Territory * Pick_Territory(void);
			void Do_Target_Selection(void);
			void Presentation(void);

		private:
			void Init_Voices(INIClass const & ini, const char * name);
			void Init_Sounds(INIClass const & ini, const char * name);
			void Init_Dimensions(INIClass const & ini, const char * name);
			void Init_Regions(INIClass const & ini, const char * name, bool vqanim);
			void Init_Art(INIClass const & ini, const char * name);
			void Init_Logo(INIClass const & ini, const char * name);
			void Init_Target(INIClass const & ini, const char * name);

			void Handle_Click(Point2D const & point, bool & selected);
			bool Select_Territory_At(Point2D const & point);
			void Update_Hovered_Territory(Point2D const & point);
			void Do_Target_Anim(State const & state, bool show_targets, bool silent);
			bool Select_Territory(Territory * territory);

			void Remove_Target_Anims(void);
			void Remove_Target_Anims2(void);

			void On_Map_Enter(void);
			void On_Map_Leave(void);
			void On_Cancel_Enter(void);
			void On_Cancel_Leave(void);

			Outcome Get_Outcome(int tick, bool & mega);
			bool Present_Ticks(int tick_from, int tick_to);

			bool Present_History(int tick_from, int tick_to);
			void Check_For_Breakout(void);
			void Set_Text(char const * text = NULL, int start_delay = 0);
			void Play_SFX(char const * name);

			void Add_Sfx_Entry(MSSfxEntry * entry) { if (entry != NULL) SfxEntries.Add(entry); }

			void Start(void);
			void End(void);

		public:
			Campaign * TourCampaign;

			Conflict SelectedConflict;

			Voices VoicePlayer;

			// Numbers of owned territories.
			int WinningThreshold;
			int LosingThreshold;
			int MegaWinningThreshold;
			int MegaLosingThreshold;

			bool Brokeout;	// The player has skipped the presentation.

			Point2D LastPoint;

			int StartTick;	// The current tick when the screen was opened.

			Point2D Position;	// Of the map screen on the hidden surface.

			int LastHoverZone;	// 1 is the map, 2 is the cancel button, -1 is neither.

			Map WorldMap;

			Point2D MapOrigin;	// Relative to Position.

			ConvertClass * TerritoryDrawer;

			ConvertClass * LogoDrawer;

			MSAnim * RegionAnim;

			Surface * ClickMapImage;	// The color of a pixel is the ID of the territory.

			int HoveredTerritoryID;	// -1 for none.

			Territory * MousedTerritory;

			ConvertClass * TargetDrawer;

			MSAnimEntry * ZoomingTarget;

			MSAnimEntry * ThrobbingTarget;

			int ThrobbingTargetDividingFrame;	// From this frame on, the animation shows the selected target.

			Rect CancelButtonRectangle;

			MSPCXAnim * CancelButtonAnim;

			MSPCXAnim * CancelButtonHoverAnim;

			char CancelButtonHovered;

			Rect TextRect;

			MSPrintAnim * TextAnim;

			char Text[256];

			MSFont * Font;

			State CurrentState;

			char *ThemeName;

			DynamicVectorClass<MSSfxEntry *> SfxEntries;
	};

	Territory * Find_Territory_By_ID(TERR_LIST & terr, int id);
	Voices::Anim * WDT_New_Voiced_Animation(Voices & voices);
	void Write_Map_INI(char const * map_name, char const * pcx1_file_name, char const * pcx2_file_name);
};

void WDT_Review_Campaign(WorldDominationTour::Campaign * campaign);
bool WDT_Select_Campaign(WorldDominationTour::Campaign * campaign, bool vq_anim);

enum WDTStateRequestEnum {
	WDT_REQ_STATE_EVERYTHING = 3,
	WDT_REQ_STATE_LAST_CYCLE = 5,
};
