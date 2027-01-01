import assert from 'node:assert/strict';
import { readdirSync, readFileSync } from 'node:fs';
import { dirname, resolve } from 'node:path';
import test from 'node:test';
import { fileURLToPath } from 'node:url';

const site = resolve(dirname(fileURLToPath(import.meta.url)), '..');
const repository = resolve(site, '../..');
const source = (path) => readFileSync(resolve(repository, path), 'utf8');

function functionBody(text, signature) {
	const signatureAt = text.indexOf(signature);
	assert.notEqual(signatureAt, -1, `Missing source function ${signature}`);
	const open = text.indexOf('{', signatureAt + signature.length);
	assert.notEqual(open, -1, `Missing body for ${signature}`);
	let depth = 0;
	for (let index = open; index < text.length; index++) {
		if (text[index] === '{') depth++;
		if (text[index] !== '}') continue;
		depth--;
		if (depth === 0) return text.slice(open + 1, index);
	}
	assert.fail(`Unterminated body for ${signature}`);
}

function assertOrdered(text, needles, label) {
	let cursor = -1;
	for (const needle of needles) {
		const next = text.indexOf(needle, cursor + 1);
		assert.notEqual(next, -1, `${label} is missing ${JSON.stringify(needle)} after offset ${cursor}`);
		cursor = next;
	}
}

test('Drop pod approach selection keeps its ordered candidates and unconditional southwest fallback', () => {
	const droppod = source('code/droppod.cpp');
	const moveTo = functionBody(
		droppod,
		'void DropPodLocomotionClass::Move_To(Coord to)',
	);

	assert.match(
		moveTo,
		/double\s+dropradius\s*=\s*\(double\)Rule->DropPodHeight\s*\/\s*DetMath::tan\(Rule->DropPodAngle\)/,
	);
	assert.equal(
		(moveTo.match(/Map\.In_Local_Radar\(dropcoord\)/g) ?? []).length,
		3,
		'the southwest fallback must not add a fourth map-area predicate',
	);
	assertOrdered(moveTo, [
		'dropcoord.X += dropradius;',
		'Direction = DPOD_DIR_NE;',
		'dropcoord.X = DestinationCoord.X - dropradius;',
		'Direction = DPOD_DIR_NW;',
		'dropcoord.X = DestinationCoord.X;',
		'dropcoord.Y = DestinationCoord.Y + dropradius;',
		'Direction = DPOD_DIR_SE;',
		'dropcoord.Y = DestinationCoord.Y - dropradius;',
		'Direction = DPOD_DIR_SW;',
	], 'Drop pod approach selection');
});

test('Drop pod directions retain their hard-coded airborne and landing-art mapping', () => {
	const header = source('code/droppod.h');
	const droppod = source('code/droppod.cpp');
	const infantry = source('code/infantry.cpp');
	const directionEnum = header.match(/enum\s+DropPodDirType\s*{([\s\S]*?)}/)?.[1];
	assert.ok(directionEnum, 'DropPodDirType is missing');
	assert.deepEqual(
		[...directionEnum.matchAll(/DPOD_DIR_(NE|NW|SE|SW)/g)].map((match) => match[1]),
		['NE', 'NW', 'SE', 'SW'],
	);

	const drawingCode = functionBody(
		droppod,
		'int DropPodLocomotionClass::Drawing_Code(void)',
	);
	assert.match(drawingCode, /Direction\s*%\s*2/);
	assertOrdered(infantry, [
		'MFCD::Retrieve("POD.SHP")',
		'Locomotion->Drawing_Code()',
	], 'Drop pod airborne shape selection');

	const process = functionBody(
		droppod,
		'bool DropPodLocomotionClass::Process(void)',
	);
	assert.match(process, /Rule->DropPod\[Direction\s*%\s*Rule->DropPod\.Count\(\)\]/);

	const moveTo = functionBody(
		droppod,
		'void DropPodLocomotionClass::Move_To(Coord to)',
	);
	assertOrdered(moveTo, [
		'dropcoord.Z += Rule->DropPodHeight;',
		'LinkedTo->Unlimbo(dropcoord, DIR_S)',
		'new AnimClass(Rule->AtmosphereEntry, dropcoord);',
	], 'Drop pod elevated entry effect');
});

test('Blocked Drop pod touchdown retains its exact damage, animation, and deletion payload', () => {
	const process = functionBody(
		source('code/droppod.cpp'),
		'bool DropPodLocomotionClass::Process(void)',
	);
	assertOrdered(process, [
		'FootClass * linked = LinkedTo;',
		'coord = linked->PositionCoord;',
		'linked->Limbo();',
		'LinkedTo->Locomotion = std::move(carried);',
		'if (!linked->Unlimbo(coord, DIR_N)) {',
		'Explosion_Damage(coord, 100, LinkedTo, Rule->C4Warhead);',
		'Combat_Anim(100, Rule->C4Warhead, LAND_CLEAR, coord)',
		'linked->Delete_Me();',
	], 'Blocked Drop pod touchdown');
});

test('DropPodWeapon remains a null default loaded before object type registration', () => {
	const rules = source('code/rules.cpp');
	const constructorAt = rules.indexOf('RulesClass::RulesClass(void) :');
	assert.notEqual(constructorAt, -1);
	const constructorOpen = rules.indexOf('{', constructorAt);
	assert.match(rules.slice(constructorAt, constructorOpen), /DropPodWeapon\(NULL\)/);

	const general = functionBody(rules, 'bool RulesClass::General(CCINIClass const & ini)');
	assert.match(
		general,
		/DropPodWeapon\s*=\s*TGet_Class\(ini,\s*GENERAL,\s*"DropPodWeapon",\s*DropPodWeapon\)/,
	);

	const addition = functionBody(rules, 'bool RulesClass::Addition(CCINIClass const & ini)');
	assertOrdered(addition, ['General(ini);', 'Objects(ini);'], 'Rules addition order');
});

test('Tiberium types register by name, stop at four, and read every rules file', () => {
	const rules = source('code/rules.cpp');
	const addition = functionBody(rules, 'bool RulesClass::Addition(CCINIClass const & ini)');
	assertOrdered(
		addition,
		['Do_ParticleSystemTypes(ini);', 'Do_Tiberiums(ini);', 'Objects(ini);'],
		'Tiberium registration order',
	);
	assert.doesNotMatch(addition, /TiberiumClass::/);

	const register = functionBody(rules, 'bool RulesClass::Do_Tiberiums(CCINIClass const & ini)');
	assert.match(register, /TiberiumClass::Find_Or_Make\(buffer\);/);

	const findOrMake = functionBody(
		source('code/tiberium.cpp'),
		'TiberiumClass * TiberiumClass::Find_Or_Make(char const * name)',
	);
	assertOrdered(findOrMake, [
		'if (Tiberiums.Count() < TIBERIUM_COUNT)',
		'TFind_Or_Make<TiberiumClass>(name, Tiberiums)',
		'return(Tiberiums[index]);',
		'return(NULL);',
	], 'Tiberium Find_Or_Make');
	assert.match(source('code/tiberium.hh'), /TIBERIUM_RIPARIUS,\s+TIBERIUM_CRUENTUS,\s+TIBERIUM_VINIFERA,\s+TIBERIUM_ABOREUS,\s+TIBERIUM_COUNT,/);

	const objects = functionBody(rules, 'bool RulesClass::Objects(CCINIClass const & ini)');
	assert.match(objects, /Tiberiums\[tibindex\]->Read_INI\(ini\);/);
});

test('Drop pod superweapon placement draws on one shared 3-per-passenger attempt budget', () => {
	const dropPods = functionBody(
		source('code/super.cpp'),
		'void SuperClass::Drop_Pods(Cell const & cell) const',
	);
	assert.match(
		dropPods,
		/int count = Random_Pick\(Rule->DropPodInfantryMinimum, Rule->DropPodInfantryMaximum\);/,
	);
	assert.match(dropPods, /int attempts = 3 \* count;/);
	assert.match(dropPods, /while \(toplace && attempts--\)/);
});

test('Find_Or_Make reserves the none aliases as null before the registry lookup', () => {
	const findOrMake = functionBody(
		source('code/findmake.h'),
		'T * TFind_Or_Make(char const * name, DynamicVectorClass<T *> const & vector)',
	);
	assertOrdered(findOrMake, [
		'strcmpi("<none>", name)',
		'strcmpi("none", name)',
		'return(new T(name));',
	], 'Find_Or_Make reserved values');
});

test('Building main-shape Image is additive to the inherited ObjectType Image reader', () => {
	const objectType = functionBody(
		source('code/objtype.cpp'),
		'bool ObjectTypeClass::Read_INI(CCINIClass const & ini)',
	);
	assert.match(
		objectType,
		/ini\.Get_String\(IniName,\s*"Image",\s*GraphicName\)/,
	);

	const building = source('code/builtype.cpp');
	const buildingRead = functionBody(
		building,
		'bool BuildingTypeClass::Read_INI(CCINIClass const & ini)',
	);
	assert.match(buildingRead, /BASECLASS::Read_INI\(ini\)/);

	const fetchImage = functionBody(
		building,
		'void BuildingTypeClass::Fetch_Building_Normal_Image(TheaterType theater)',
	);
	assert.match(
		fetchImage,
		/ArtINI\.Get_String\(Graphic_Name\(\),\s*"Image",\s*"",\s*buffer,\s*sizeof\(buffer\)\)/,
	);
	assertOrdered(fetchImage, [
		'ArtINI.Get_String(Graphic_Name(), "Image", "", buffer, sizeof(buffer));',
		'if (strlen(buffer)) {',
		'_makepath(fullname, NULL, NULL, buffer, ext);',
		'_makepath(fullname, NULL, NULL, Graphic_Name(), ext);',
		'ImageData = MFCD::Retrieve(fullname);',
	], 'Building main-shape selection');
	assert.doesNotMatch(fetchImage, /\bGraphicName\s*=/);
});

test('Every field the launch file reader carries is used', () => {
	const header = source('code/launch/launchini.h');
	const config = source('code/launch/launchini.cpp');
	const users = [
		functionBody(config, 'void Log_Handicaps(Launch::INIConfig const & config)'),
		functionBody(config, 'Launch::INIConfig::LaunchType Launch::INIConfig::Launch_Type(void) const'),
		functionBody(config, 'bool Launch::INIConfig::Is_Launchable(std::string & fault) const'),
		functionBody(config, 'std::string Launch::INIConfig::Describe_Fault(Launch::FaultSite const & site, std::string const & text) const'),
		functionBody(config, 'std::string Launch::INIConfig::Computer_Name(SlotType const & slot) const'),
		functionBody(config, 'void Launch::INIConfig::To_Request(Launch::Message::Request & request) const'),
		functionBody(config, 'void Launch::INIConfig::To_Session(Launch::Message::Session & session) const'),
		functionBody(config, 'void Launch::INIConfig::To_Network(Launch::Message::Network & network) const'),
	].join('\n');

	const fields = [];
	for (const line of header.split('\n')) {
		const declaration = /^\t{2,3}(?!static |enum |struct |\/)[A-Za-z_][^;(]*?[\s>*&]([A-Za-z_]\w*)\s*(?:=[^;]*)?;\s*$/.exec(line);
		if (declaration) fields.push(declaration[1]);
	}
	assert.ok(fields.length > 30, `expected the reader to carry many fields, found ${fields.length}`);

	for (const field of fields) {
		assert.match(
			users,
			new RegExp(String.raw`\b${field}\b`),
			`${field} is read from a launch file but the launch request does not use it`,
		);
	}
});

test('Every name a match shows passes through the session', () => {
	const shown = /Shown_(?:Seat_)?Name\(/;

	// Each of these strings puts a player's name on the screen.
	const naming = [
		'TXT_TO', 'TXT_CONNECTION_LOST', 'TXT_LEFT_GAME', 'TXT_PLAYER_DEFEATED', 'TXT_RECONNECTING_TO',
		'TXT_HAS_ALLIED', 'TXT_AT_WAR', 'TXT_SPECIAL_WARNING', 'TXT_PLAYER_CHANGED_SPEED',
		'TXT_PLAYER_CHANGED_LATENCY', 'TXT_CHAT_TAGGED', 'TXT_CHAT_TO_PLAYER', 'TXT_MOVIE_SKIP_ONE',
		'TXT_RECONNECT_KICK_RECEIVED', 'TXT_CONTROL_GRANTED', 'TXT_CONTROL_WITHDRAWN',
	];
	const named = new RegExp(String.raw`\b(?:${naming.join('|')})\b`, 'g');

	// A string handed to one of these is formatted inside it, so the helper's body is checked instead.
	const formatters = [
		['code/event.cpp', 'void EventClass::Announce_Setting_Change(int text) const'],
	];
	const handed = new RegExp(String.raw`\b(?:${formatters.map(([, signature]) => signature.match(/(\w+)\(/)[1]).join('|')})\(`);

	// The lobby dialogs come before a match, and a launch file never opens them.
	const lobby = new Set(['netdlg2.cpp', 'skirmish.cpp']);
	const files = readdirSync(resolve(repository, 'code')).filter((name) => name.endsWith('.cpp') && !lobby.has(name));

	let formats = 0;
	for (const file of files) {
		const text = source(`code/${file}`);
		for (const match of text.matchAll(named)) {
			const start = Math.max(
				text.lastIndexOf(';', match.index),
				text.lastIndexOf('{', match.index),
				text.lastIndexOf('}', match.index),
			) + 1;

			if (handed.test(text.slice(start, text.indexOf(';', match.index)))) {
				formats++;
				continue;
			}

			// A string fetched in one statement is formatted in a later one.
			let end = text.indexOf(';', match.index);
			while (end !== -1 && end - start < 1000 && !text.slice(start, end).includes('printf(')) {
				end = text.indexOf(';', end + 1);
			}
			const line = text.slice(0, match.index).split('\n').length;
			assert.ok(end !== -1 && end - start < 1000, `code/${file}:${line} fetches ${match[0]} and never formats it`);

			formats++;
			assert.match(
				text.slice(start, end),
				shown,
				`code/${file}:${line} formats ${match[0]} with a name that does not pass through the session`,
			);
		}
	}
	assert.ok(formats >= 17, `expected the names in every match message to be found, found ${formats}`);

	for (const [path, signature] of formatters) {
		const body = functionBody(source(path), signature);
		assert.ok(
			body.split(';').some((statement) => statement.includes('printf(') && shown.test(statement)),
			`${signature} in ${path} formats a name that does not pass through the session`,
		);
	}

	// These draw or keep a name without a string of their own.
	const draws = [
		['code/ui/screens/diplomacy/uidiplomacydlg.cpp', 'UIDiplomacyRow Player_Row(HouseClass const * house, UIDiplomacyState const & state)'],
		['code/ui/screens/diplomacy/uidiplomacydlg.cpp', 'UIDiplomacyRow Observer_Row(HouseClass const * house, UIDiplomacyState const & state)'],
		['code/ui/screens/diplomacy/uidiplomacydlg.cpp', 'std::string Footer_Text(void)'],
		['code/progress.cpp', 'void ProgressScreenClass::Set_Graphic_Data('],
		['code/chat.cpp', 'void Chat_Show(HouseClass const * sender'],
		['code/ipxmgr.cpp', 'void IPXManagerClass::Multiplayer_Debug_Print(int top)'],
		['code/mpscore.cpp', 'void MultiScore::Tally_Score(void)'],
		['code/ui/screens/desync/uidesyncdlg.cpp', 'virtual void Read(UIDesyncState & state) override'],
		['code/queue.cpp', 'static UIReconnectState Reconnect_Notice(FrameSyncStruct * their, int num_conn, int seconds)'],
	];
	for (const [path, signature] of draws) {
		const body = functionBody(definitionFrom(source(path), signature), signature);
		assert.match(body, shown, `${signature} in ${path} shows a player without asking the session how`);

		for (const statement of body.split(';')) {
			if (/IniName|->Name\b|Connection_Name\(|Left_Name\(/.test(statement)
				&& /printf\(|Fancy_Text_Print\(|WM_SETTEXT|ListBox_AddString\(|strncpy\(|\.Name = /.test(statement)) {
				assert.match(statement, shown, `${signature} in ${path} shows a name the session did not choose: ${statement.trim()}`);
			}
		}
	}
});

test('A session node is left to its own constructor rather than zeroed by hand', () => {
	assert.doesNotMatch(
		source('code/netdlg2.cpp'),
		/memset\(who, 0, sizeof\(\*who\)\)/,
		'zeroing a node by hand would wipe the defaults its constructor sets',
	);
});

test('House assignment takes each seat as written before the neutral houses exist', () => {
	const assign = functionBody(source('code/scenario.cpp'), 'void Assign_Houses(void)');

	assertOrdered(assign, [
		'housep->SpawnWaypoint = player->Player.SpawnChoice;',
		'(HousesType)seat->Player.House;',
		'seat->Player.Color;',
		'seat->Player.Handicap >= 0',
		'housep->SpawnWaypoint = seat->Player.SpawnChoice;',
		'seat->Player.ID = housep->HeapID;',
	], 'a seated house takes its country, color, difficulty and start position');

	assert.doesNotMatch(assign, /Random_Pick/, 'every country and color is drawn before the houses are created');

	assertOrdered(assign, [
		'Seated_Node(seatnum)',
		'Make_Ally',
		'{"Neutral", "Special"}',
	], 'the alliance table names seats, so it is applied before any house that is not one');
});

test('A chosen start position keeps its number and is claimed before the game picks', () => {
	const scenario = source('code/scenario.cpp');

	const assign = functionBody(
		scenario.slice(scenario.search(/static void Assign_Start_Positions\(bool official\)\s*\{/)),
		'static void Assign_Start_Positions(bool official)',
	);
	assertOrdered(assign, [
		'housep->SpawnWaypoint = -1;',
		'if (official && !choices) {',
		'open[spot] = spot < look_for && Scen->Is_Valid_Waypoint(spot);',
		'if (spot < MAX_PLAYERS && open[spot]) {',
		'held[spot] = true;',
		'housep->SpawnWaypoint >= 0) {',
		'best = candidates[Random_Pick(0, count - 1)];',
		'housep->SpawnWaypoint = best;',
	], 'every named position is held before the game picks for anybody who named none');

	const read = functionBody(
		scenario.slice(scenario.search(/ScenarioState Read_Scenario_INI\(CCINIClass const & ini, bool is_mapgen\)\s*\{/)),
		'ScenarioState Read_Scenario_INI(CCINIClass const & ini, bool is_mapgen)',
	);
	assertOrdered(read, [
		'Scen->Read_Waypoints(ini);',
		'Assign_Start_Positions(official);',
		'Read_Spawn_Houses(ini);',
		'TeamTypeClass::Read_All(AIINI, SCOPE_GLOBAL);',
	], 'positions are settled and the spawn house sections read before any team, trigger or object');
});

test('A house following a map plan builds under the campaign rules', () => {
	const house = source('code/house.cpp');

	assert.match(
		functionBody(house, 'bool HouseClass::Can_Build_Here(BuildingTypeClass *building, Cell const & cell)'),
		/if \(Scen->Is_Campaign_Base_AI\(\)\) \{\s*return\(true\);/,
		'the compactness test passes for a house following a map plan',
	);
	assert.match(
		functionBody(house, 'bool HouseClass::AI_Needs_Power_First(BuildingTypeClass * type) const'),
		/return\(!Scen->Is_Campaign_Base_AI\(\) && type->Drain \+ Drain > Power - PowerSurplus/,
		'a power plant is inserted only for a house not following a map plan',
	);
	assert.match(
		functionBody(house, 'int HouseClass::Expert_AI(void)'),
		/if \(!Scen->Is_Campaign_Base_AI\(\)\) \{/,
		'money and fire-sale interventions run only for a house not following a map plan',
	);
	assert.match(
		functionBody(house, 'void HouseClass::Invalidate_Base_Node_Position(BuildingClass * building)'),
		/building->Class->IsBaseDefense && !Scen->Is_Campaign_Base_AI\(\)/,
		'a base defense node is retired only for a house not following a map plan',
	);
	assert.match(
		functionBody(source('code/scenario.cpp'), 'bool ScenarioClass::Is_Campaign_Base_AI(void) const'),
		/Session\.Type == GAME_NORMAL \|\| IsMPAIBaseNodes/,
		'the campaign rules apply in a campaign or when the map asks for them',
	);
});

test('Starting units are placed from three to thirty-two cells out and are no longer scattered', () => {
	const scenario = source('code/scenario.cpp');

	assert.match(
		source('code/scenario.h'),
		/int Scan_Place_Object\(ObjectClass \* obj, Cell const & cell, int min_dist = 1, int max_dist = 31\);/,
		'the base unit keeps the one-to-thirty-one search by default',
	);

	const scan = functionBody(
		scenario,
		'int Scan_Place_Object(ObjectClass * obj, Cell const & cell, int min_dist, int max_dist)',
	);
	assertOrdered(scan, [
		'if (Map.In_Radar(cell)) {',
		'for (dist = min_dist; dist <= max_dist; dist++) {',
		'newcell = Clip_Move(cell, rot, dist);',
		'newcell = Clip_Scatter(newcell, 1);',
		'if (Map.In_Radar(newcell) && !skipit) {',
	], 'the start cell is tried first, then each distance from min_dist to max_dist, inside the playfield only');

	const create = functionBody(
		scenario.slice(scenario.search(/static void Create_Units\(bool official\)\s*\{/)),
		'static void Create_Units(bool official)',
	);
	assert.match(create, /int average_cost = total_objs > 0 \? total_cost \/ total_objs : 0;/, 'an empty pool gives a zero budget instead of dividing by zero');
	assert.match(create, /constexpr int MIN_PLACEMENT_DISTANCE = 3;/);
	assert.match(create, /constexpr int MAX_PLACEMENT_DISTANCE = 32;/);
	assertOrdered(create, [
		'tech = infantry[Random_Pick(0, infantry.Count() - 1)];',
		'if (tech == NULL) {',
		'break;',
		'tech->Create_One_Of(hptr)',
	], 'a house with nothing left to draw stops before calling through a type it never picked');
	assertOrdered(create, [
		'if (!Scan_Place_Object(obj, centroid)) {',
		'Scan_Place_Object(obj, centroid, MIN_PLACEMENT_DISTANCE, MAX_PLACEMENT_DISTANCE)',
		'DebugString("Finished unit generation. Random number is %d\\n", Random_Pick(0, 65535));',
	], 'the base unit keeps the default search, the random objects use the ring, and the sync checkpoint stays last');
	assert.equal(
		(create.match(/Scan_Place_Object\(obj, centroid\)/g) ?? []).length,
		1,
		'only the base unit is placed with the default search',
	);
	assert.doesNotMatch(create, /->Scatter\(/, 'no starting object is scattered after placement');
	assert.doesNotMatch(create, /deployed_list/, 'the list that existed only to scatter is gone');
});

test('The campaign handicap pair lives on the session, and the mission reader never asks the launcher', () => {
	const scenario = source('code/scenario.cpp');

	assertOrdered(
		functionBody(scenario, 'ScenarioState Read_Scenario_INI(CCINIClass const & ini, bool is_mapgen)'),
		[
			'Scen->Difficulty = Session.CampaignDifficulty;',
			'Scen->CDifficulty = Session.CampaignCDifficulty;',
		],
		'the mission takes the pair the session carries',
	);
	assert.doesNotMatch(
		scenario,
		/#include "launch\/launchini\.h"/,
		'the mission reader has no line to the launch file reader',
	);

	assertOrdered(
		functionBody(source('code/init.cpp'), 'bool Select_Game(bool )'),
		[
			'Session.CampaignDifficulty = (DiffType)Options.Difficulty;',
			'Session.CampaignCDifficulty = (DiffType)(DIFF_COUNT - 1 - Options.Difficulty);',
		],
		'the menu derives the pair the mission reader used to compute, ahead of the start',
	);
});

test('A campaign spawn writes the game its own state and nothing more', () => {
	const apply = source('code/launch/launcher_apply.cpp');

	assertOrdered(functionBody(apply, 'void Apply_Campaign(Launch::Game const & game, Launch::Machine const & machine)'), [
		'Session.Type = GAME_NORMAL;',
		'Session.CampaignDifficulty = (DiffType)options.CampaignPlayerDifficulty;',
		'Session.CampaignCDifficulty = (DiffType)options.CampaignComputerDifficulty;',
		'Scen->Campaign = (CampaignType)options.Campaign;',
		'new (&Environment) EnvironmentClass;',
		'Environment.Globals[flag] = true;',
	], 'a campaign launch lands in the game’s own state');

	assertOrdered(functionBody(source('code/init.cpp'), 'bool Select_Game(bool )'), [
		'Launcher.Has_Started() ? Scen->Campaign : CAMPAIGN_NONE',
		'Scen->Set_Global_To(index, Environment.Globals[index]);',
	], 'a spawned mission is named by the file and starts with the flags it carried');
});

test('A resume is checked before it is loaded, and the save answers for the rest', () => {
	const apply = source('code/launch/launcher_apply.cpp');

	assertOrdered(functionBody(source('code/launch/gamelaunch.cpp'), 'bool Launch::Machine::From_Load(Launch::Message::Load const & request, bool network, std::string & fault, Launch::FaultSite * site)'), [
		'request.Save.empty()',
		'request.GameSpeed &&',
	], 'a resume without a save is rejected before the save is looked for');

	assertOrdered(functionBody(source('code/launch/launcher.cpp'), 'bool LauncherClass::Start(bool & gameloaded)'), [
		'FileConfig->Is_Launchable(fault)',
		'Start_Saved_Game()',
		'Start_New_Game()',
	], 'the launch file is checked before anything starts');

	assertOrdered(functionBody(source('code/launch/launcher.cpp'), 'bool LauncherClass::Start_Saved_Game(void)'), [
		'Check_Saved_Game(load, machine, fault, site)',
		'Reject_Setting(site, fault)',
		'Apply_Load(load, machine, fault)',
	], 'a resume is checked, and rejected in the terms of the file that asked, before the load');

	assertOrdered(functionBody(apply, 'bool LauncherClass::Check_Saved_Game(Launch::Message::Load const & request, Launch::Machine & machine, std::string & fault, Launch::FaultSite & site)'), [
		'machine.From_Load(request, false, fault, &site)',
		'Get_Savefile_Info(name, &info)',
		'info.Get_Internal_Version() != ExpectedGameVersion',
		'type == GAME_IPX',
		'machine.From_Load(request, true, fault, &site)',
	], 'a load is checked before anything in the game changes');

	assertOrdered(functionBody(apply, 'bool LauncherClass::Apply_Load(Launch::Message::Load const & request, Launch::Machine const & machine, std::string & fault)'), [
		'Add_Human_Players(humans, machine);',
		'Wire_Network(machine, fault)',
		'Session.LoadGame = true;',
		'LoadOptionsClass().Load_File(name)',
		'Reconcile_Players()',
	], 'a network resume seats the players and opens the network before the save is read');

	assertOrdered(functionBody(source('code/ui/screens/gameopt/uigameoptdlg.cpp'), 'void UI_Game_Options_State(UIGameOptionsState & state)'), [
		'state.Solo = (Session.Type == GAME_NORMAL || Session.Type == GAME_SKIRMISH);',
		'state.SaveEnabled = SaveManager.Is_Multiplayer_Saving_Allowed();',
	], 'a network game offers the synchronized save in the options menu');

	assertOrdered(functionBody(source('code/saveload.cpp'), 'bool Reconcile_Players(void)'), [
		'stricmp(Session.Players[i]->Name, Houses[house]->IniName) == 0',
		'Session.Players[i]->Player.ID = found->HeapID;',
		'Houses[Session.Players[0]->Player.ID] != PlayerPtr',
		'housep->IsHuman = false;',
		'housep->IQ = Rule->MaxIQ;',
	], 'every seat is matched and this machine identified before any house changes hands');

	for (const [file, signature] of [
		['code/saveload.cpp', 'bool Reconcile_Players(void)'],
		['code/house.cpp', 'void HouseClass::AI_Takeover(void)'],
	]) {
		assert.doesNotMatch(
			functionBody(source(file), signature),
			/Fetch_String\(TXT_COMPUTER\)/,
			`${signature} leaves a departed player's name on the seat they held`,
		);
	}

	assertOrdered(functionBody(source('code/saveload.cpp'), 'bool Load_Game(const char *file_name)'), [
		'Session.Type = (GameType)info.Get_Game_Type();',
		'Post_Load_Game();',
		'Session.CampaignDifficulty = Scen->Difficulty;',
		'Session.CampaignCDifficulty = Scen->CDifficulty;',
	], 'a load takes the kind of game and the campaign pair from the save');
});

test('Saved games are named in one folder rather than searched for', () => {
	const gamedirs = source('code/gamedirs.cpp');

	assertOrdered(functionBody(gamedirs, 'std::string Saved_Game_Name(char const * filename)'), [
		'Own_Folder_Name(SavedGamesFolder, filename)',
	], 'a saved game is named inside the folder saved games are kept in');

	assertOrdered(functionBody(gamedirs, 'static std::string Own_Folder_Name(char const * folder, char const * filename)'), [
		'UserDirectory + folder',
		'CreateDirectory(path.c_str(), NULL);',
	], 'and that folder sits in the user directory and is made on the way');

	for (const [file, signature] of [
		['code/saveload.cpp', 'bool Save_Game(const char *file_name, char const * descr)'],
		['code/saveload.cpp', 'bool Load_Game(const char *file_name)'],
		['code/saveload.cpp', 'bool Get_Savefile_Info(char const * name, SaveVersionInfo * info)'],
		['code/loaddlg.cpp', 'void LoadOptionsClass::Gather_Files(void)'],
		['code/loaddlg.cpp', 'bool LoadOptionsClass::Files_Present(void)'],
		['code/loaddlg.cpp', 'bool LoadOptionsClass::Delete_File(const char * file_name)'],
	]) {
		assert.match(
			functionBody(source(file), signature),
			/Saved_Game_Name\(/,
			`${signature} names the folder saved games are kept in`,
		);
	}

	assert.doesNotMatch(
		functionBody(source('code/loaddlg.cpp'), 'void LoadOptionsClass::Gather_Files(void)') +
			functionBody(source('code/loaddlg.cpp'), 'bool LoadOptionsClass::Files_Present(void)'),
		/Search_Files\(/,
		'the listing no longer scans the folders the game reads from',
	);
});

test('Automatic saves are serviced at the frame boundary ahead of the pending write', () => {
	assertOrdered(functionBody(source('code/mainloop.cpp'), 'bool Main_Loop(void)'), [
		'Frame++;',
		'Process_Deferred_Deletion();',
		'SaveManager.Service();',
	], 'the save manager runs after the frame has retired its dead objects');
	assertOrdered(functionBody(source('code/savemgr.cpp'), 'void SaveManagerClass::Service(void)'), [
		'Autosave_Service();',
		'Quick_Save_Service();',
		'Process_Pending_Save_Game();',
		'Post_Pending_Notice();',
		'Process_Pending_Load_Game();',
	], 'an automatic save is written after the frame has retired its dead objects, its outcome is reported once the file is written, and an agreed load comes after both');
});

// A definition that shares its text with a forward declaration is found from the end.
function definitionFrom(text, signature) {
	const at = text.lastIndexOf(signature);
	assert.notEqual(at, -1, `Missing source function ${signature}`);
	return text.slice(at);
}

test('An out-of-sync frame is reported before the players are asked to decide', () => {
	assertOrdered(definitionFrom(source('code/queue.cpp'), 'static int Execute_DoList(int max_houses, HousesType base_house,'), [
		'Report_Out_Of_Sync(mismatches, mismatch_count, CRC, ARRAY_SIZE(CRC));',
		'Multiplayer_Load_Is_Pending()',
		'DesyncDialog.Run()',
		'Destroy_Connection(id, -1);',
		'Sign_Off_Match();',
	], 'the report describes the frame before any decision changes the session');
});

test('A launched network game records why it ended before the game stops', () => {
	assertOrdered(definitionFrom(source('code/queue.cpp'), 'static void Queue_AI_Multiplayer(void)'), [
		'Launcher.On_Scenario_Ended(Wait_Failure_End(rc));',
		'Stop_Game(!is_error);',
		'Launcher.On_All_Players_Loaded();',
		'Launcher.On_Scenario_Ended(Wait_Failure_End(rc));',
		'Stop_Game(!is_error);',
		'Launcher.On_Scenario_Ended(Launch::ScenarioEnd::DESYNC);',
		'Stop_Game();',
	], 'each failed wait and a failed frame record the end before the game stops, and a passed start wait is recorded');

	assertOrdered(functionBody(source('code/conquer.cpp'), 'void Main_Game(int argc, char * argv[])'), [
		'Main_Loop()',
		'GameLoopActive = false;',
		'Launcher.On_Scenario_Ended(Launch::ScenarioEnd::LEFT);',
	], 'a scenario still open when the game loop ends is recorded as left');
});

test('A multiplayer load replaces the match around the seats it keeps', () => {
	assertOrdered(functionBody(source('code/savemgr.cpp'), 'bool SaveManagerClass::Perform_Multiplayer_Load(char const * file_name)'), [
		'PacketTransport->Discard_In_Buffers();',
		'Ipx.Delete_Connection(Ipx.Connection_ID(0));',
		'DoList.clear();',
		'Session.LoadGame = true;',
		'LoadOptionsClass().Load_File(file_name)',
		'Reconcile_Players()',
		'Session.Create_Connections()',
		'Launcher.Announce_Master();',
		'Reset_Multiplayer_Save_State();',
	], 'the old traffic is discarded, the save read, the seats matched, and the connections rebuilt in that order');

	const gameopt = source('code/ui/screens/gameopt/uigameoptdlg.cpp');

	assert.match(
		functionBody(gameopt, 'void UI_Game_Options_State(UIGameOptionsState & state)'),
		/state\.LoadEnabled = SaveManager\.Multiplayer_Load_Is_Allowed\(\)/,
		'the internet options offer the load the master starts for every machine',
	);

	assertOrdered(functionBody(gameopt, 'UIGameOptionsChoice UI_Game_Options_Dialog(void)'), [
		'!state.Solo && choice == UI_GAME_OPTIONS_LOAD',
		'SpecialDialog = SDLG_LOAD;',
	], 'a network game defers the list to the menu loop rather than opening it inside a frame');

	assert.match(
		functionBody(gameopt, 'virtual bool Load(void) override'),
		/LoadOptionsClass\(\)\.Load\(\)/,
		'a solo game opens its list, over the menu',
	);

	assertOrdered(functionBody(source('code/ui/screens/gameopt/uigameopt.cpp'), 'void UIGameOptionsPresenterClass::Execute(UIIntent const & intent)'), [
		'!State.Solo || Service.Load()',
		'Choice = UI_GAME_OPTIONS_LOAD;',
	], 'and the menu closes with the load only once a game has been loaded');

	assertOrdered(definitionFrom(source('code/conquer.cpp'), 'void Ingame_Menu_Dialog(void)'), [
		'case SDLG_OPTIONS:',
		'case SDLG_LOAD:',
		'Multiplayer_Load_Prompt()',
	], 'the menu loop opens the multiplayer list between frames, where the match keeps running under it');
});

test('A match against other machines is assembled whole and wired to its network last', () => {
	const reader = source('code/launch/launchini.cpp');
	const apply = source('code/launch/launcher_apply.cpp');

	assertOrdered(functionBody(reader, 'void Launch::Read_Spawn_INI(INIClass const & ini, Message::Request & request, INIConfig & config)'), [
		'config.Read_INI(ini);',
		'config.To_Request(request);',
	], 'the file is read and turned into a request');

	assertOrdered(functionBody(source('code/launch/launcher.cpp'), 'bool LauncherClass::Start_New_Game(void)'), [
		'game.From_Message(play.Game, Limits(), fault, &site)',
		'machine.From_Request(play, game, fault, &site)',
		'Apply(game, machine, fault)',
		'Session.Type == GAME_INTERNET && !Wire_Network(machine, fault)',
	], 'the match is checked and assembled before its network is opened');

	assertOrdered(functionBody(apply, 'bool LauncherClass::Wire_Network(Launch::Machine const & machine, std::string & fault)'), [
		'Ipx.Configure_Tunnel(',
		'Ipx.Configure_Direct_Peers(',
		'Ipx.Add_Peer(Session.Players[index]->Address);',
		'if (!Ipx.Init()) {',
	], 'the transport is chosen, the peers named, and only then the network opened');

	assertOrdered(functionBody(source('code/scenario.cpp'), 'static NodeNameType * Seated_Node(int seat)'), [
		'Session.Players[i]->Player.ID == seat',
		'Session.Computers[i]->Player.ID == seat',
	], 'a seat is found by the house it was assigned, not by its place in the list');


	assert.match(
		functionBody(apply, 'void Apply_Match(Launch::Game const & game, Launch::Machine const & machine)'),
		/networked \? GAME_INTERNET : GAME_SKIRMISH;/,
		'one assembly serves both kinds of match',
	);

	assertOrdered(functionBody(apply, 'void Add_Human_Players(Launch::Game const & game, Launch::Machine const & machine)'), [
		'add_human(machine.LocalPlayer);',
		'index != machine.LocalPlayer',
	], 'the local seat leads the player list the rest of the game reads');

	assertOrdered(functionBody(apply, 'void Apply_Match(Launch::Game const & game, Launch::Machine const & machine)'), [
		'GAME_INTERNET : GAME_SKIRMISH;',
		'Apply_Match_Options(game, machine);',
		'Seed = int(*game.Seed);',
		'CustomSeed = game.Seed;',
		'Add_Human_Players(game, machine);',
		'Session.LocalPlayer = machine.LocalPlayer;',
	], 'the seed is set with the match options before any player is added');

	assertOrdered(functionBody(source('code/scenario.cpp'), 'void Seed_And_Draw_Players(void)'), [
		'Init_Random();',
		'Draw_Player_Choices();',
		'Session.PlayerHouse = (HousesType)Session.Players[0]->Player.House;',
	], 'random countries and colors are drawn from the seeded scenario numbers before the player’s house is read');

	assertOrdered(functionBody(source('code/init.cpp'), 'bool Select_Game(bool )'), [
		'Seed_And_Draw_Players();',
		'Start_Scenario(Scen->ScenarioName',
	], 'a new game draws them before its scenario starts');

	assertOrdered(functionBody(source('code/launch/launcher.cpp'), 'void LauncherClass::Run_Picture(void)'), [
		'Launch::Set_Up_Picture(picture, campaign, Limits(), game, machine, fault, &site)',
		'Apply(game, machine, fault)',
		'Seed_And_Draw_Players();',
		'MapPicture::Draw(picture, fault)',
	], 'a picture draws its seats’ random countries and colors as a launched match does');

	assertOrdered(functionBody(source('code/launch/gamelaunch.cpp'), 'bool Launch::Game::From_Message(Launch::Message::Game const & request, LimitsType const & limits, std::string & fault, Launch::FaultSite * site)'), [
		'!game.Players[index - 1].Human',
		'player.Color != -1 && game.Players[other].Color == player.Color',
		'Same_Name(game.Players[other].Name, game.Players[index].Name)',
	], 'the player order the machines share is what the order, color and name rules are checked for');
});

test('The scenario file is kept from its first read and carried in the save', () => {
	const scenario = source('code/scenario.cpp');

	assertOrdered(functionBody(definitionFrom(scenario, 'static int Load_Scenario_File(CCINIClass & ini, char const * name, bool withdigest)'), 'static int Load_Scenario_File(CCINIClass & ini, char const * name, bool withdigest)'), [
		'Scen->SourceFile.Matches(name)',
		'Load_Held_Scenario_File(ini, name, withdigest)',
		'Read_Map_File(name, bytes)',
		'Scen->SourceFile.Assign(name, std::move(bytes));',
	], 'a file the scenario already has is read from memory, and a fresh read is kept');

	assert.match(
		functionBody(source('code/init.cpp'), 'bool Select_Game(bool )'),
		/Scen->SourceFile\.Clear\(\);/,
		'a new game starts with no file kept from an earlier one',
	);

	assertOrdered(functionBody(scenario, 'bool Read_Scenario(char const * fname)'), [
		'file_read = Load_Scenario_File(requested, name, true) != 0;',
		'strcpy(Scen->ScenarioName, name);',
		'state = Read_Scenario_INI(requested);',
	], 'the scenario is read once, through the holder');

	assertOrdered(functionBody(scenario, 'ScenarioState Read_Scenario_INI(CCINIClass const & ini, bool is_mapgen)'), [
		'Scen->SourceFile.Clear();',
		'Scen->SourceFile.Matches(buffer)',
		'Load_Held_Scenario_File(mini, buffer, false);',
	], 'a generated map holds no file, and the sidecar comes from the holder when it is the same file');

	assertOrdered(functionBody(scenario, 'void ScenarioClass::Serialize(SaveStreamClass & stream)'), [
		'stream.Is_Loading() || DeploymentConfig.CarryScenarioFile',
		'stream.Serialize(SourceFile);',
	], 'a save includes the held file where the deployment asked for it, and a load always reads it');

	assert.match(
		functionBody(source('code/deploymentconfig.cpp'), 'void DeploymentConfigClass::Read_INI(INIClass const & ini)'),
		/CarryScenarioFile = ini\.Get_Bool\("Saves", "CarryScenarioFile", CarryScenarioFile\);/,
		'the deployment configuration decides whether the file is carried',
	);
});

test('A seed file played as a scenario is held to the ranges the dialog allows', () => {
	assertOrdered(functionBody(source('code/scenario.cpp'), 'bool Read_Scenario(char const * fname)'), [
		'RandomMapGen.SeedData.Load(',
		'RandomMapGen.SeedData.Fixup_Settings();',
		'RandomMapGen.Generate_Random_Map(',
	], 'the settings are checked after they are read and before anything is built from them');

	assertOrdered(functionBody(source('code/mapgen.cpp'), 'void MapSeedClass::Read_INI(INIClass const & ini)'), [
		'Reset_Settings();',
		'ini.Get_String("RandomMap", "Description"',
	], 'a setting the file leaves out starts from its default, not from what the generator last held');
});

test('A map file may ask to be generated, and is built from the match seed', () => {
	assertOrdered(functionBody(source('code/scenario.cpp'), 'bool Read_Scenario(char const * fname)'), [
		'random_map = requested.Get_Bool("Basic", "RandomMap", false);',
		'Scen->IsRandom = is_seed_file || random_map;',
		'RandomMapGen.SeedData.Read_INI(requested);',
		'RandomMapGen.SeedData.Fixup_Settings();',
		'RandomMapGen.SeedData.Seed = Seed;',
		'state = RandomMapGen.Generate_Random_Map(false, random_map ? &requested : NULL);',
		'if (state == ScenarioState::Ok) {',
		'Multiplayer_Last_Minute_Fixups();',
	], 'the file decides before the branch, its settings are checked, and the match seed replaces its own after the check');

	const mapgen = source('code/mapgen.cpp');
	const initMap = functionBody(mapgen, 'ScenarioState MapGeneratorClass::Init_Map(bool full_init, CCINIClass * scenario)');

	assertOrdered(initMap, [
		'CCINIClass & ini = scenario != NULL ? *scenario : generated;',
		'ini.Put_String("Map", "Theater"',
		'ScenarioState const state = Read_Scenario_INI(ini, true);',
		'ScenarioInit--;',
		'return(state);',
	], 'the generator writes its own entries over the requesting file before the scenario is read from it, and a file that fails to read stops the build');

	const lighting = [...initMap.slice(0, initMap.indexOf('Read_Scenario_INI(ini, true)')).matchAll(/ini\.Put_Float\("Lighting", "(\w+)"/g)].map((match) => match[1]);
	assert.deepEqual(lighting, ['Ambient', 'Red', 'Green', 'Blue', 'Ground', 'Level'], 'the key page names every [Lighting] entry the generator writes');
	const readScenario = functionBody(source('code/scenario.cpp'), 'bool ScenarioClass::Read_INI(CCINIClass const & ini)');
	for (const key of lighting) {
		assert.ok(readScenario.includes(`ini.Get_Float(LIGHTING, "${key}"`), `the scenario reads the [Lighting] ${key} the generator writes`);
	}

	assertOrdered(functionBody(mapgen, 'ScenarioState MapGeneratorClass::Generate_Random_Map(bool full_init, CCINIClass * scenario)'), [
		'ScenarioState const state = Init_Map(full_init, scenario);',
		'return(state);',
		'return(ScenarioState::Ok);',
	], 'and the failure reaches the scenario loader, which reports it as it would any map');
});

test('Owning a factory is asked of the whole list rather than of its first entries', () => {
	const house = source('code/house.cpp');

	assert.match(
		functionBody(house, 'bool HouseClass::Can_Make_Money(void)'),
		/Owns_Any\(ABQuantity, Rule->BuildWeapons\)/,
		'the money check asks the whole war factory list',
	);
	assert.match(
		functionBody(house, 'bool HouseClass::AI_Raise_Money(UrgencyType urgency)'),
		/Owns_Any\(ABQuantity, Rule->BuildWeapons\)/,
		'a house selling its base back asks the whole war factory list',
	);
	assert.doesNotMatch(house, /BuildWeapons\[[01]\]/, 'no entry of the war factory list is read by position');
});

test('The bundled pad aircraft share averages the whole list behind one guarded test', () => {
	const builtype = source('code/builtype.cpp');

	assert.match(
		functionBody(builtype, 'bool BuildingTypeClass::Is_Pad_Aircraft_Dock(void) const'),
		/Rule->PadAircraft\.Count\(\) == 0/,
		'an empty list bundles no price',
	);
	assert.match(
		functionBody(builtype, 'int BuildingTypeClass::Raw_Cost(void) const'),
		/total \/ Rule->PadAircraft\.Count\(\)/,
		'the share is the average over every entry',
	);
	assert.doesNotMatch(builtype, /PadAircraft\[1\]/, 'the second entry is no longer read by position');
});

test('A house counts every listed construction yard type towards its own', () => {
	for (const path of ['code/house.cpp', 'code/building.cpp', 'code/unit.cpp', 'code/objtype.cpp', 'code/cell.cpp', 'code/init.cpp']) {
		assert.doesNotMatch(source(path), /BuildConst\[0\]/, `${path} reads no construction yard by position`);
	}
	assert.match(
		functionBody(source('code/objtype.cpp'), 'bool ObjectTypeClass::Can_Be_Built_At(BuildingClass const * building, bool needsnopower, bool legal, HouseClass const * house) const'),
		/Rule->BuildConst\.Is_In_List\(building->Class\)/,
		'every listed yard produces only for the country its record names',
	);
});

test('The economy counts every listed refinery and harvester and prices a preferred one', () => {
	const house = source('code/house.cpp');

	assert.doesNotMatch(house, /HarvesterUnit\[0\]|BuildRefinery\[0\]/, 'no refinery or harvester is read by position');
	assertOrdered(functionBody(house, 'bool HouseClass::Can_Make_Money(void)'), [
		'Get_Preferred(Rule->BuildRefinery)',
		'Get_Preferred(Rule->HarvesterUnit)',
		'Owns_Any(ABQuantity, Rule->BuildRefinery)',
		'Owns_Any(AUQuantity, Rule->HarvesterUnit)',
	], 'the money check prices a preferred entry and counts the whole list');
	assert.match(
		source('code/foot.cpp'),
		/Count_Owned\(House->AUQuantity, Rule->HarvesterUnit\)/,
		'the harvester census counts every listed type',
	);
});

test('The harvester truce shields, discounts and refuses theft over the same list', () => {
	assert.match(source('code/house.cpp'), /units -= Count_Owned\(UQuantity, Rule->HarvesterUnit\);/, 'the defeat test discounts every listed type');
	assert.match(source('code/infantry.cpp'), /Rule->HarvesterUnit\.Is_In_List\(\(\(UnitClass \*\)object\)->Class\)/, 'the thief test compares the vehicle type');
	assert.match(source('code/combat.cpp'), /HarvesterUnit\.Is_In_List/, 'blast damage exempts every listed type');
});

test('The base plan seeds a listed construction yard and survives an unownable list', () => {
	assertOrdered(functionBody(source('code/house.cpp'), 'void HouseClass::Make_Base_Nodes(void)'), [
		'Rule->BuildConst.Is_In_List(buildables[index])',
		'Get_First_Acted(Rule->BuildPower)',
		'if (power != NULL)',
		'if (startingqueue.Count() < 3)',
	], 'the plan starts from the first listed yard, guards the power entry, and stops short of weaving into an empty queue');
});

test('One resolver answers which type of a role a house builds, against the country it acts as', () => {
	const header = source('code/house.h');
	const house = source('code/house.cpp');

	assertOrdered(header, ['int Acted_Mask(void) const;', 'Get_First_Acted(', 'Get_Preferred('], 'the seam is declared once');
	assert.doesNotMatch(header, /Get_First_Ownable/, 'the country-index resolver is gone');
	assert.doesNotMatch(house, /HouseTypes\.ID\(Class\)/, 'no site shifts by the house\'s own country');
	assert.equal((house.match(/Acted_Mask\(\)/g) ?? []).length, 4, 'the buildable scan and the three defense scans ask the seam');
	assert.match(functionBody(house, 'int HouseClass::Acted_Mask(void) const'), /1 << ActLike/, 'the seam answers for the acted country');
});

test('A house acts for its own country and reads ActsLike as a name or a position', () => {
	const house = source('code/house.cpp');

	assertOrdered(functionBody(house, 'HouseClass::HouseClass(HouseTypeClass const * type)'), [
		'!Class->IsMultiplayPassive',
		'ActLike = Class->House;',
	], 'the default is the house\'s own country, except for a passive one');
	assertOrdered(functionBody(house, 'static HousesType Acts_Like_From(char const * section, char const * value, HousesType defvalue)'), [
		'stricmp(value, "<none>")',
		'HouseTypeClass::From_Name(value)',
		'atoi(value)',
		'house >= HouseTypes.Count()',
	], 'a name is tried before a position, and an unknown value is refused');
	assert.doesNotMatch(house, /strnicmp\(Class->Name\(\), "GDI"/, 'the name-prefix rule is gone');
});

test('Base building reads its side rather than comparing country names', () => {
	const house = source('code/house.cpp');
	const rules = source('code/rules.cpp');

	assert.doesNotMatch(house, /stricmp\(Class->IniName/, 'no fork compares the country name');
	assertOrdered(functionBody(house, 'void HouseClass::Make_Base_Nodes(void)'), [
		'Acted_Side()',
		'side->AIBaseDefenseCoefficient',
		'Get_First_Acted(side->AIWallTowers)',
		'side->IsAIBuildsWalls',
	], 'the plan reads its side');
	assertOrdered(functionBody(rules, 'bool RulesClass::Objects(CCINIClass const & ini)'), [
		'HouseTypes[house]->Read_INI(ini);',
		'Sides[side]->Read_INI(ini);',
	], 'the side sections are read after every country has named its side');
	assertOrdered(functionBody(rules, 'bool RulesClass::General(CCINIClass const & ini)'), [
		'first->RegularPowerPlant = GDIPowerPlant;',
		'second->RegularPowerPlant = NodRegularPower;',
	], 'the first two sides are seeded from the legacy keys as each file sets them');
	assert.match(
		functionBody(source('code/side.cpp'), 'bool SideClass::Read_INI(CCINIClass const & ini)'),
		/TGet_Class\(ini, Name\(\), "RegularPowerPlant", RegularPowerPlant\)/,
		'a side reads its own section',
	);
});

test('The art side comes from the player country rather than a name comparison', () => {
	const scenario = source('code/scenario.cpp');
	const readScenario = functionBody(scenario, 'ScenarioState Read_Scenario_INI(CCINIClass const & ini, bool is_mapgen)');

	assert.doesNotMatch(readScenario, /IsGDI/, 'the flag is gone');
	assertOrdered(readScenario, [
		'HouseTypeClass::From_Name(buffer)',
		'Prep_For_Side_Or_First(playerside)',
		'Scen->SpeechSide = playerside;',
	], 'the country is resolved, its side prepared with a fallback, and the speech seeded from it');
	assert.match(functionBody(scenario, 'SideType Side_For_Player(void)'), /HouseTypes\[house\]->Side/, 'the presented side is the player country\'s');
});

test('An AI trigger names its side by its position', () => {
	const process = functionBody(source('code/aitrig.cpp'), 'bool AITriggerTypeClass::Process(HouseClass *house, HouseClass *enemy, bool skip_base_defense)');

	assertOrdered(process, ['MultiSide > 0', 'HouseTypes[house->ActLike]->Side', '(SideType)(MultiSide - 1)'], 'the field is a side position compared with the acted side');
	assert.doesNotMatch(process, /HOUSE_GOOD|HOUSE_BAD/, 'no country constant is compared');
});

test('The hunter-seeker comes from the acted side', () => {
	const superweapon = source('code/super.cpp');

	assert.match(superweapon, /side->HunterSeeker/, 'the acted side names the drone');
	assert.doesNotMatch(superweapon, /GDIHunterSeeker|NodHunterSeeker/, 'the legacy pair is not consulted');
});

test('A base unit is handed out through the resolver', () => {
	assert.match(source('code/rules.h'), /TypeList<UnitTypeClass const \*> BaseUnit;/, 'the key is a list');
	assert.match(source('code/scenario.cpp'), /hptr->Get_Preferred\(Rule->BaseUnit\)/, 'the starting base unit is the preferred entry');
	assert.match(source('code/cell.cpp'), /object->House->Get_Preferred\(Rule->BaseUnit\)/, 'the crate rescue hands out the preferred entry');
});

test('A player without a country draws one from the lobby roster', () => {
	assertOrdered(functionBody(source('code/scenario.cpp'), 'void Draw_Player_Choices(void)'), [
		'HouseTypes[country]->IsMultiplay',
		'node->Player.House == -1',
		'countries[Random_Pick(0, int(countries.size()) - 1)]',
	], 'only a player who names no country draws one, from the roster');
});

test('A lobby side entry carries its country', () => {
	const lobby = source('code/ui/screens/netlobby/uinetlobbydlg.cpp');

	assertOrdered(functionBody(lobby, 'void UINetLobbyEngineServiceClass::Read(UINetLobbyState & state)'), [
		'house->IsMultiplay',
		'option.Value = index;',
		'if (index == Session.House) {',
	], 'each entry carries its country and the list is positioned by the country it holds');
	assertOrdered(functionBody(lobby, 'void UINetLobbyEngineServiceClass::Set_Side(int index)'), [
		'Net2Country_At(index)',
		'Session.House = country;',
	], 'the selection is read back through its country');
	assertOrdered(functionBody(source('code/netdlg2.cpp'), 'int Net2Country_At(int index)'), [
		'HouseTypes[country]->IsMultiplay',
		'return(country);',
	], 'a row names the country standing at it');
	assert.match(
		functionBody(source('code/ui/screens/skirmish/uiskirmishdlg.cpp'), 'static void Remember_Preferences(UISkirmishState const & state)'),
		/Session\.House = state\.Sides\[state\.Side\]\.Value;/,
		'the skirmish list stores a country, not a position',
	);
});

test('A side is declared in the side list alone', () => {
	const ccini = source('code/ccini.cpp');

	assert.doesNotMatch(
		functionBody(ccini, 'SideType CCINIClass::Get_Side(char const * section, char const * entry, SideType defvalue) const'),
		/new SideClass/,
		'an unknown side name creates nothing',
	);
	assert.doesNotMatch(
		functionBody(ccini, 'TypeList<int> CCINIClass::Get_House_List(const char * section, const char * entry, TypeList<int> defvalue) const'),
		/SideClass::From_Name/,
		'a side name is not expanded into its countries',
	);
	assert.match(
		functionBody(source('code/houstype.cpp'), 'bool HouseTypeClass::Read_INI(CCINIClass const & ini)'),
		/Sides\[oldside\]->Houses\.Is_In_List\(\(int\)House\)/,
		'a country the side list placed keeps that side',
	);
});

test('Shape facing selection admits four counts and keeps northwest on index zero', () => {
	const face = source('code/face.h');
	const select = functionBody(face, 'inline int Shape_Facing_Index(DirType dir, int count)');

	assertOrdered(select, ['case 8:', 'case 16:', 'case 32:', 'case 64:', 'default:'], 'the supported counts');
	assert.match(select, /Round_To_8\(\)\s*\+\s*1\)\s*%\s*8/, 'eight facings keep the bias they always had');
	assert.match(select, /Round_To_16\(\)\s*\+\s*2\)\s*%\s*16/, 'sixteen facings bias by an eighth of a turn');
	assert.match(select, /Round_To_32\(\)\s*\+\s*4\)\s*%\s*32/, 'thirty-two facings bias by an eighth of a turn');
	assert.match(select, /Round_To_64\(\)\s*\+\s*8\)\s*%\s*64/, 'sixty-four facings bias by an eighth of a turn');
	assert.match(select, /default:\s*return\(0\)/, 'any other count draws index zero');
});

test('The turret strip is derived from eight walk blocks whatever the hull is cut into', () => {
	const unit = functionBody(
		source('code/unit.cpp'),
		'void UnitClass::Unit_Draw_Shape(Point2D xdrawpoint, Rect xcliprect, int brightness) const',
	);

	assert.match(unit, /turretframe\s*=\s*FACING_COUNT\s*\*\s*Class->WalkFrames/, 'the derived strip follows eight walk blocks');
	assert.match(unit, /Class->StartTurretFrame/, 'authored artwork may move the strip');
	assert.match(unit, /Shape_Facing_Index\(SecondaryFacing\.Current\(\), Class->TurretFacings\)/, 'the turret uses its own count');
	assert.match(unit, /Shape_Facing_Index\(PrimaryFacing\.Current\(\), Class->Facings\)/, 'the hull uses its own count');
});

test('An isometric tile type keeps its whole artwork path', () => {
	const isotype = source('code/isotype.cpp');

	assert.match(source('code/isotype.h'), /std::string Filename;/, 'the path is no longer a fixed record');
	assert.doesNotMatch(isotype, /strncpy\(tile->Filename/, 'no copy truncates the composed path');
	assert.match(isotype, /tile->Filename = file_path;/, 'the composed path is kept whole');
	assert.match(
		functionBody(isotype, 'int IsometricTileTypeClass::Load_Tile_Data(void)'),
		/CCFileClass file\(Filename\.c_str\(\)\)/,
		'the reload opens the whole name',
	);
});

test('No engine source names a built-in theater by enumerator', () => {
	const declared = source('code/theater.hh');
	assert.doesNotMatch(declared, /THEATER_TEMPERATE|THEATER_SNOW|THEATER_COUNT/, 'the enum names no theater and no count');

	for (const path of ['code/init.cpp', 'code/isotype.cpp', 'code/objtype.cpp', 'code/map.cpp',
		'code/logic.cpp', 'code/unit.cpp', 'code/cell.cpp', 'code/terrain.cpp',
		'code/tactical.cpp', 'code/mapgen.cpp', 'code/scenario.cpp', 'code/display.cpp']) {
		assert.doesNotMatch(source(path), /THEATER_TEMPERATE|THEATER_SNOW|THEATER_COUNT/,
			`${path} decides nothing by a built-in theater's number`);
	}
});

test('The theater roster replaces the built-in pair rather than adding to it', () => {
	const roster = functionBody(source('code/init.cpp'), 'void Prepare_Theater_Roster(void)');

	assertOrdered(roster, [
		'Rule->Do_Theaters(*RuleINI)',
		'Addon_Installed(ADDON_FIRESTORM)',
		'Rule->Do_Theaters(FSRuleINI)',
		'if (!declared)',
		'TheaterClass::One_Time()',
	], 'the roster is read before the built-in pair is seeded');

	assert.doesNotMatch(roster, /Addon_Enabled/, 'a theater position must not move with the addon');
});

test('An out of range theater yields a theater that names nothing', () => {
	const reference = functionBody(
		source('code/theater.cpp'),
		'TheaterClass const & TheaterClass::As_Reference(TheaterType theater)',
	);

	assert.match(reference, /\(unsigned\)theater >= \(unsigned\)Theaters\.Count\(\)/, 'the index is bounded on both sides');
	assert.match(reference, /return\(_unknown\)/, 'an unusable index yields the empty theater');
	assert.match(reference, /_unknown\(NULL, false\)/, 'the placeholder stays out of the theater list');

	assert.match(
		functionBody(source('code/theater.cpp'), 'TheaterClass::TheaterClass(char const * name, bool listed)'),
		/if \(listed\) \{\s*Theaters\.Add\(this\);/,
		'only a listed theater joins the list',
	);
});

test('A map naming no declared theater falls back rather than indexing', () => {
	const fetch = functionBody(
		source('code/ccini.cpp'),
		'TheaterType CCINIClass::Get_TheaterType(char const * section, char const * entry, TheaterType defvalue) const',
	);

	assertOrdered(fetch, [
		'TheaterClass::From_Name(buffer)',
		'if (theater != THEATER_NONE)',
		'DebugString',
		'return(defvalue)',
	], 'an unmatched name is reported and replaced by the default');
});

test('New theater artwork is renamed by image letter, not by a prefix list', () => {
	const objtype = source('code/objtype.cpp');
	const rename = functionBody(
		objtype,
		'void ObjectTypeClass::Theater_Naming_Convention(char * name, TheaterType theater) const',
	);

	assert.match(rename, /TheaterClass::As_Reference\(theater\)\.Char/, 'the letter comes from the theater');
	assert.match(rename, /Theaters\[index\]->Char/, 'a name qualifies by carrying some theater letter');
	assert.doesNotMatch(objtype, /"ga"|"na"|"gt"|"nt"|"ca"|"ct"/, 'no fixed prefix list remains');
	assert.match(
		functionBody(objtype, 'void ObjectTypeClass::Fetch_Normal_Image(void)'),
		/Theater_Naming_Convention\(fullname, Scen->Theater\)/,
		'the shape fetch calls the convention rather than repeating it',
	);
});

test('The deployment names the files the game reads', () => {
	const config = functionBody(
		source('code/deploymentconfig.cpp'),
		'void DeploymentConfigClass::Read_INI(INIClass const & ini)',
	);

	for (const [key, member] of [
		['Rules', 'RulesFile'],
		['RulesExpansion', 'RulesExpansionFile'],
		['Art', 'ArtFile'],
		['Settings', 'SettingsFile'],
	]) {
		assert.match(
			config,
			new RegExp(`${member} = ini\\.Get_String\\("Files", "${key}", ${member}\\.c_str\\(\\)\\);`),
			`the deployment names its ${key} file`,
		);
	}

	assert.match(
		config,
		/SchemePaletteFile = ini\.Get_String\("Palettes", "Scheme", SchemePaletteFile\.c_str\(\)\);/,
		'and the palette it starts from',
	);

	const init = source('code/init.cpp');

	assert.match(
		init,
		/CCFileClass rules_file\(DeploymentConfig\.RulesFile\.c_str\(\)\);/,
		'the rules are read from the file the deployment names',
	);

	assert.match(
		init,
		/Read_Palette\(SchemePalette, DeploymentConfig\.SchemePaletteFile\.c_str\(\)\);/,
		'the palettes are read through the names it gives',
	);

	assert.match(
		functionBody(source('code/addon.cpp'), 'void Detect_Addons(void)'),
		/CCFileClass\(DeploymentConfig\.RulesExpansionFile\.c_str\(\)\)\.Is_Available\(\)/,
		'the expansion is looked for under the name the deployment gives it',
	);
});

test('Every building placement path asks whether the overlay may be built over', () => {
	assert.match(
		source('code/overtype.h'),
		/bool Can_Build_Over\(void\) const \{return\(IsBuildableOver && !IsWall\);\}/,
		'a wall is refused before the key is consulted',
	);

	assert.match(
		functionBody(source('code/cell.cpp'), 'bool CellClass::Is_Clear_To_Build(SpeedType loco, BuildingTypeClass * what, HouseClass * who) const'),
		/OverlayTypes\[Overlay\]->Can_Build_Over\(\)/,
		'a player placing a building asks it',
	);

	assert.match(
		functionBody(source('code/builtype.cpp'), 'int BuildingTypeClass::Flush_For_Placement(Cell const & cell, HouseClass * house) const'),
		/OverlayTypes\[cptr\.Overlay\]->Can_Build_Over\(\)/,
		'a computer house laying its base asks it',
	);

	assert.match(
		functionBody(source('code/house.cpp'), 'void HouseClass::AI_Build_Wall(void)'),
		/OverlayTypes\[cellptr->Overlay\]->Can_Build_Over\(\)/,
		'a computer house running a wall line asks it',
	);
});

test('The sidebar offers only a type some factory can build', () => {
	const buildables = functionBody(source('code/building.cpp'), 'void BuildingClass::Update_Buildables(void)');

	assert.match(
		buildables,
		/auto should_be_on_sidebar = \[this\]\(ObjectTypeClass const \* type\) \{\s*return\(PlayerPtr->Can_Build\(type, false, true\) != 0\s*&& \(type->Can_Be_Built_At\(this, false, false, PlayerPtr\) \|\| type->Who_Can_Build_Me\(true, false, false, PlayerPtr\) != NULL\)\);/,
		'a cameo needs a buildable type and a factory both, and a build-limited type still counts',
	);

	assert.equal(
		buildables.match(/should_be_on_sidebar\(/g)?.length,
		4,
		'all four type loops ask through the one test',
	);

	assert.equal(
		buildables.match(/Can_Build\(/g)?.length,
		1,
		'and none of them asks a second way',
	);
});

test('The sidebar sweep re-checks buildability behind its rules key', () => {
	const recalc = functionBody(source('code/sidebar.cpp'), 'bool SidebarClass::StripClass::Recalc(void)');

	assert.match(
		recalc,
		/ok = who != NULL && who->House->Can_Build\(tech, !Rule->IsRecheckPrerequisites, true\);/,
		'the key supplies the forced argument, and the result stays a truth test so a build-limited cameo is kept',
	);

	assert.match(
		recalc,
		/EventClass::ABANDON_COUNT/,
		'the abandon travels as an event, because the sweep runs for the local player alone',
	);
});

test('A harvester let out of a factory goes to work', () => {
	const percell = functionBody(source('code/unit.cpp'), 'void UnitClass::Per_Cell_Process(PCPType why)');

	assertOrdered(
		percell,
		['} else if (Class->IsToHarvest || Class->IsToVeinHarvest) {', 'Assign_Mission(MISSION_HARVEST);'],
		'the capability alone decides it, so an armed harvester is let out to work too',
	);

	const idle = functionBody(source('code/unit.cpp'), 'bool UnitClass::Enter_Idle_Mode(bool initial, bool resume_waypoint)');

	assertOrdered(
		idle,
		['if (Class->IsToHarvest || Class->IsToVeinHarvest) {', '} else if (!Is_Weapon_Equipped()) {'],
		'the idle fork asks what the vehicle does before it asks what it carries',
	);

	assert.equal(
		idle.match(/Idle_Guard_Mission\(\)/g)?.length,
		2,
		'both the harvester refusal and the armed branch take the same guard decision',
	);
});

test('The docking bay search rates candidates in a width that cannot overflow', () => {
	const search = functionBody(source('code/techno.cpp'), 'BuildingClass * TechnoClass::Find_Docking_Bay(BuildingTypeClass const * b, bool friendly, bool unoccupied) const');

	assert.doesNotMatch(
		search,
		/Relative_Distance\(/,
		'the int-wide squared distance is gone, because it turns negative past about 181 cells',
	);

	assertOrdered(
		search,
		['long long bestval = -1;', 'long long dist = (dx * dx) + (dy * dy);', 'if (bestval == -1 || dist < bestval'],
		'the running best and each candidate are both held wide enough for any map',
	);
});

test('A harvester weighs every dock type and the queue at each', () => {
	const harvest = functionBody(source('code/unit.cpp'), 'int UnitClass::Do_MISSION_HARVEST(void)');

	assertOrdered(
		harvest,
		['Find_Docking_Bay(Class->Dock, false, false, &freedist);', 'ScenarioInit++;', 'Find_Docking_Bay(Class->Dock, false, false, &anydist);', 'ScenarioInit--;'],
		'the whole list is weighed twice over, once for free bays and once counting reserved ones',
	);

	assert.match(
		harvest,
		/freedist > anydist \+ Queue_Wait_Distance\(anybay\)/,
		'and a far free bay only wins by more than the wait at the near one is worth',
	);

	const wait = functionBody(source('code/unit.cpp'), 'int UnitClass::Queue_Wait_Distance(BuildingClass * dock) const');

	assertOrdered(
		wait,
		['dock->Contact_With_Whom()', 'waiter->QueuedDock == dock', 'DriveLocomotionClass::Travel_Leptons(Class->MaxSpeed, frames)'],
		'the wait is the load being handed over plus the loads queued behind it, priced as distance',
	);

	const unit = source('code/unit.cpp');

	assertOrdered(
		unit,
		['stream.Serialize(QueuedDock);', 'crc(QueuedDock->Fetch_ID());', 'if (QueuedDock == target) {'],
		'the place in line survives a save, joins the checksum, and drops when the building does',
	);
});

test('A free unit may come from any of the three object heaps', () => {
	const lookup = functionBody(
		source('code/ccini.cpp'),
		'TechnoTypeClass const * CCINIClass::Get_Foot_Type(char const * section, char const * entry, TechnoTypeClass const * defvalue) const',
	);

	assertOrdered(
		lookup,
		['UnitTypeClass::From_Name(buffer)', 'InfantryTypeClass::From_Name(buffer)', 'AircraftTypeClass::From_Name(buffer)'],
		'a name is looked for among vehicles first, then infantry, then aircraft',
	);

	assert.doesNotMatch(
		lookup,
		/Find_Or_Make/,
		'and a name in none of them invents no type',
	);

	const grant = functionBody(source('code/building.cpp'), 'void BuildingClass::Place_Free_Unit(void)');

	assertOrdered(
		grant,
		[
			'type->Fetch_RTTI() == RTTI_AIRCRAFTTYPE',
			'Place_Free_Aircraft(static_cast<AircraftTypeClass const *>(type))',
			'type->Fetch_RTTI() == RTTI_INFANTRYTYPE',
			'new InfantryClass(static_cast<InfantryTypeClass const *>(type), House)',
			'new UnitClass(unittype, House)',
		],
		'each heap builds the object its own class calls for',
	);

	assertOrdered(
		grant,
		['harvests = unittype->IsToHarvest || unittype->IsToVeinHarvest;', 'if (harvests) {', 'Assign_Mission(MISSION_HARVEST)', 'Enter_Idle_Mode(true)'],
		'and only a vehicle that harvests is sent harvesting',
	);

	const padded = functionBody(source('code/builtype.cpp'), 'bool BuildingTypeClass::Is_Pad_Aircraft_Dock(void) const');

	assert.match(
		padded,
		/if \(FreeUnit != NULL && FreeUnit->Fetch_RTTI\(\) == RTTI_AIRCRAFTTYPE\) \{/,
		'a free aircraft is priced in place of the pad aircraft',
	);

	const opening = functionBody(source('code/building.cpp'), 'void BuildingClass::Grand_Opening(bool captured)');

	assert.match(
		opening,
		/bool const gives_aircraft = Class->FreeUnit != NULL && Class->FreeUnit->Fetch_RTTI\(\) == RTTI_AIRCRAFTTYPE;\s*if \([^)]*Rule->PadAircraft\.Count\(\) > 0 && !gives_aircraft\)/,
		'and handed over in place of it, even when the free aircraft could not be placed and was refunded',
	);

	assert.match(
		opening,
		/Place_Free_Aircraft\(Rule->PadAircraft\[0\]\)/,
		'both grants stand an aircraft on the structure the one way',
	);
});

test('A rally point is set with the plain click', () => {
	const action = functionBody(
		source('code/techno.cpp'),
		'ActionType TechnoClass::What_Action(Cell const & cell, bool check_fog, bool disallow_force) const',
	);

	assertOrdered(
		action,
		['if (Is_Move_Override()) {', 'if (!disallow_force && altdown == Options.AltToRally) {', 'return(ACTION_RALLY_TO_POINT);'],
		'the key the rally point answers to comes from the setting rather than from the force-move key alone',
	);

	const clicked = functionBody(
		source('code/building.cpp'),
		'ActionType BuildingClass::What_Action(ObjectClass const * object, bool disallow_force) const',
	);

	assertOrdered(
		clicked,
		['} else if (Is_Move_Override()) {', 'if (altdown != Options.AltToRally) {'],
		'a click on an object asks the same question of the same predicate',
	);

	assert.match(
		functionBody(source('code/options.cpp'), 'void OptionsClass::Load_Settings(void)'),
		/AltToRally = ConfigINI\.Get_Bool\("Options", "AltToRally", AltToRally\);/,
		'and the player owns it in their own settings file',
	);
});

test('An EM pulse can be refused by type', () => {
	const read = functionBody(source('code/techtype.cpp'), 'bool TechnoTypeClass::Read_INI(CCINIClass const & ini)');

	assertOrdered(
		read,
		['if (ini.Is_Present(Name(), "ImmuneToEMP")) {', 'IsImmuneToEMP = ini.Get_Bool(Name(), "ImmuneToEMP", false);'],
		'an absent entry leaves the answer an earlier layer gave',
	);

	assert.match(
		functionBody(source('code/techtype.cpp'), 'bool TechnoTypeClass::Is_Immune_To_EMP(void) const'),
		/return\(IsImmuneToEMP\.value_or\(false\)\);/,
		'a type that has been told nothing is not immune',
	);

	for (const [path, signature] of [
		['code/builtype.cpp', 'bool BuildingTypeClass::Is_Immune_To_EMP(void) const'],
		['code/unittype.cpp', 'bool UnitTypeClass::Is_Immune_To_EMP(void) const'],
	]) {
		assert.match(
			functionBody(source(path), signature),
			/return\(IsImmuneToEMP\.value_or\(IsCoreDefender\)\);/,
			`${signature} takes its default from the core defender flag`,
		);
	}

	const pulse = functionBody(source('code/empulse.cpp'), 'void EMPulseClass::Create(TechnoClass * source)');

	assertOrdered(
		pulse,
		[
			'if (!aircraft->Class->Is_Immune_To_EMP()) {',
			'if (!foot->TClass->Is_Immune_To_EMP()) {',
			'if (!building->Class->Is_Immune_To_EMP()) {',
			'bool immune = techno->TClass->Is_Immune_To_EMP();',
		],
		'every effect a pulse has asks the same question',
	);

	assertOrdered(
		pulse,
		['if (caught) {', 'if (immune) {', 'techno->Spring_Tag(TEVENT_PARALYZED, techno, CELL_NONE, false, source);'],
		'and an immune object springs its trigger in place of the stun',
	);
});

test('A type can set how many pips its row has', () => {
	const techtype = source('code/techtype.cpp');

	assertOrdered(
		functionBody(techtype, 'bool TechnoTypeClass::Read_INI(CCINIClass const & ini)'),
		['if (ini.Is_Present(Name(), "MaxPips")) {', 'MaxPips = std::max(ini.Get_Int(Name(), "MaxPips", 0), 0);'],
		'an absent entry leaves the length an earlier layer gave',
	);

	assertOrdered(
		functionBody(techtype, 'int TechnoTypeClass::Max_Pips(void) const'),
		[
			'return(MaxPips.value_or(10));',
			'return(std::min(MaxAmmo, MaxPips.value_or(5)));',
			'return(MaxPips.value_or(5));',
			'return(std::min(MaxPassengers, MaxPips.value_or(5)));',
			'return(MaxPips.value_or(8));',
		],
		'every pip scale keeps its own length as the default',
	);

	assert.match(
		functionBody(source('code/builtype.cpp'), 'int BuildingTypeClass::Max_Pips(void) const'),
		/int maxpips = MaxPips\.value_or\(\(Width\(\) \* ISO_TILE_PIXEL_W\) \/ 8\);/,
		'and a structure keeps the allowance it sizes from its own footprint',
	);
});

test('A repairing vehicle keeps its own deploy cursor', () => {
	const action = functionBody(
		source('code/unit.cpp'),
		'ActionType UnitClass::What_Action(ObjectClass const * object, bool disallow_force) const',
	);

	assertOrdered(
		action,
		[
			'bool deploying = object == this && (action == ACTION_SELF || action == ACTION_NO_DEPLOY);',
			'if (Combat_Damage() < 0 && House->Is_Player_Commanded()) {',
			'} else if ( object->RTTI != RTTI_BUILDING && !deploying && action != ACTION_TOGGLE_SELECT ) {',
		],
		'the repair rules run after the deploy rules and must not overwrite them',
	);
});

test('Both halves of the drag gesture read the same system setting', () => {
	assert.match(
		functionBody(source('code/display.cpp'), 'void DisplayClass::Mouse_Left_Held(Point2D const & point)'),
		/if \(abs\(travel\.X\) > GetSystemMetrics\(SM_CXDRAG\) \|\| abs\(travel\.Y\) > GetSystemMetrics\(SM_CYDRAG\)\) \{/,
		'a band starts at the distance the system calls a drag',
	);

	assert.match(
		functionBody(source('code/scroll.cpp'), 'void ScrollClass::Scroll_Coast(Point2D const & point)'),
		/GetSystemMetrics\(SM_CXDRAG\) \* 2/,
		'and coast scrolling keeps reading the same setting, doubled',
	);
});

test('A solo game may keep running while the window is away', () => {
	assert.match(
		functionBody(source('code/options.cpp'), 'void OptionsClass::Load_Settings(void)'),
		/SimulateWhileUnfocused = ConfigINI\.Get_Bool\("Options", "SimulateWhileUnfocused", SimulateWhileUnfocused\);/,
		'the player owns it in their own settings file',
	);

	assertOrdered(
		functionBody(source('code/mainloop.cpp'), 'static void Check_For_Focus_Loss(void)'),
		[
			'bool parks = !Session.Is_Connected() && !Options.SimulateWhileUnfocused;',
			'while (!GameInFocus) {',
			'if (!parks || PlayerAborts) {',
			'break;',
			'std::this_thread::sleep_for(std::chrono::milliseconds(10));',
		],
		'and only a session that parks waits for the focus to come back',
	);

	assert.equal(
		(source('code/mainloop.cpp').match(/while \(!GameInFocus\)/g) ?? []).length,
		1,
		'the rule is written once, not once per copy of the loop',
	);
});

test('A game played alone is paced by its own speed table', () => {
	const mainloop = source('code/mainloop.cpp');

	assert.match(
		functionBody(definitionFrom(mainloop, 'static int Target_Frame_Rate(void)'), 'static int Target_Frame_Rate(void)'),
		/NetTiming::Solo_Game_Speed_Frame_Rate\(Session\.Options\.GameSpeed\)/,
		'a solo game takes its rate from the single-player table',
	);
	assert.doesNotMatch(
		functionBody(definitionFrom(mainloop, 'bool Main_Loop(void)'), 'bool Main_Loop(void)'),
		/FrameTimer\s*=\s*(Session\.)?Options\.GameSpeed/,
		'the speed setting is a frame rate, not a count of timer ticks',
	);
	assert.match(
		functionBody(definitionFrom(mainloop, 'bool Main_Loop(void)'), 'bool Main_Loop(void)'),
		/int const frame_rate = Target_Frame_Rate\(\);\s+FrameTimer = pacer\.Next_Wait\(frame_rate\);/,
		'and each frame waits whatever keeps the average on that rate',
	);
	assert.doesNotMatch(
		functionBody(definitionFrom(mainloop, 'void Sync_Delay(void)'), 'void Sync_Delay(void)'),
		/GAME_NORMAL|GAME_SKIRMISH/,
		'one wait serves every kind of game',
	);
	assert.doesNotMatch(
		source('code/queue.cpp'),
		/static int Game_Speed_Frame_Rate/,
		'and the table is kept in one place',
	);
	assert.doesNotMatch(source('code/_timer.h'), /NetFrameTimer/, 'one timer holds every frame to its rate');
	assert.doesNotMatch(
		source('code/mstimer.cpp'),
		/MillisecondSystemTimerClass::MillisecondSystemTimerClass/,
		'and arming it each frame asks Windows for nothing',
	);
	assert.match(
		source('code/mstimer.cpp'),
		/ControlMask = PROCESS_POWER_THROTTLING_IGNORE_TIMER_RESOLUTION;/,
		'and the millisecond request holds while the window is out of sight',
	);
	assertOrdered(functionBody(definitionFrom(mainloop, 'void Sync_Delay(void)'), 'void Sync_Delay(void)'), [
		'static CDTimerClass<MillisecondSystemTimerClass> fps_timer;',
		'LastFramesPerSecond = FramesThisSecond;',
		'fps_timer = 1000;',
	], 'frames are counted over a second of the millisecond clock, not sixty ticks of the old one');
});

test('An insignificant unit dies without announcing it', () => {
	assert.equal(
		functionBody(source('code/foot.cpp'), 'void FootClass::Death_Announcement(TechnoClass const * ) const')
			.replace(/[\s]+/g, ' ')
			.trim(),
		'if (IsOwnedByPlayer && !TClass->IsInsignificant) { LastRadarEventCell = Destination_Coord().As_Cell(); Speak(VOX_UNIT_LOST); }',
		'the voice and the remembered cell are refused together',
	);

	assert.equal(
		(source('code/foot.cpp').match(/Speak\(VOX_UNIT_LOST\)/g) ?? []).length,
		1,
		'and the announcement has one site, inherited by every kind of foot object',
	);
});

test('A Tiberium overlay is chosen inside the type that owns it', () => {
	const cell = source('code/cell.cpp');
	const signature = 'static OverlayType Tiberium_Overlay_Here(CellClass const & cell, TiberiumClass const & tiberium)';
	const overlay = functionBody(definitionFrom(cell, signature), signature);

	assertOrdered(
		overlay,
		[
			'if (cell.Ramp != RAMP_NONE) {',
			'if (cell.Ramp > RAMP_SOUTH || tiberium.RampVariety < 4) {',
			'return(OVERLAY_NONE);',
			'tiberium.RampVariety / 4',
		],
		'the slope branch refuses a slope the set has no overlay for before it divides by their count',
	);

	assert.match(
		functionBody(cell, 'void CellClass::Cell_Color(RGBClass & lowcolor, RGBClass & highcolor) const'),
		/Tiberium_Overlay_Here\(\*this, \*tiberium\)/,
		'and the radar picks its color by the same rule',
	);

	assertOrdered(
		functionBody(cell, 'void CellClass::Remove_Steep_Slope_Tiberium(void)'),
		['OverlayTypes[Overlay]->IsTiberium', 'Ramp_Type(SubTile) > RAMP_SOUTH', 'Overlay = OVERLAY_NONE;'],
		'and Tiberium a map puts on a steep slope is cleared',
	);

	assertOrdered(
		functionBody(source('code/scenario.cpp'), 'ScenarioState Read_Scenario_INI(CCINIClass const & ini, bool is_mapgen)'),
		[
			'OverlayClass::Read_INI(ini);',
			'cptr->Remove_Steep_Slope_Tiberium();',
			'cptr->Recalc_Attributes();',
			'TiberiumClass::Init_Tiberium_Growth_System();',
		],
		'once, as the map loads, before the growth and spread lists are built',
	);

	assert.doesNotMatch(
		functionBody(cell, 'void CellClass::Recalc_Attributes(int cell_height)'),
		/Ramp_Type\(SubTile\) > RAMP_SOUTH/,
		'and a cell recalculated during play keeps its overlay',
	);

	assert.match(
		functionBody(source('code/cell.cpp'), 'bool CellClass::Place_Tiberium(TiberiumType tib, int data)'),
		/HeapID \+ Random_Pick\(0, tiberium->Variety - 1\)/,
		'and a bare cell germinates inside the flat overlays the type owns',
	);
});

test('Every Tiberium overlay set is read with twelve growth stages', () => {
	const read = functionBody(
		source('code/tiberium.cpp'),
		'bool TiberiumClass::Read_INI(CCINIClass const & ini)',
	);

	assert.equal(
		(read.match(/FrameCount = 12;/g) ?? []).length,
		4,
		'each arm of the Image switch carries the same count',
	);

	assert.equal(
		(read.match(/FrameCount = (?!12;)/g) ?? []).length,
		0,
		'and no arm carries another',
	);

	assertOrdered(
		read,
		[
			'case 2:',
			'Overlay = OverlayTypes[OVERLAY_LARGE_TIBERIUM01];',
			'RampVariety = 0;',
			'FrameCount = 12;',
			'case 3:',
		],
		'the large-Tiberium arm names its own overlay and no slope overlays, whatever an earlier read set',
	);
});

test('A screen capture is named in the folder it is kept in', () => {
	const capture = functionBody(
		source('code/init.cpp'),
		'class ScreenCaptureCommandClass',
	);

	assertOrdered(
		capture,
		[
			'sprintf(fname, "SCRN%04d.png", index);',
			'path = Screenshot_Name(fname);',
			'} while (RawFileClass(path.c_str()).Is_Available());',
			'RawFileClass file(path.c_str());',
		],
		'the free number is looked for in that folder alone, and the file is opened by name',
	);

	for (const [pattern, why] of [
		[/CCFileClass/, 'nothing consults the read path or the archives for it'],
		[/GetFileAttributes/, 'and the file layer is asked rather than the platform'],
	]) {
		assert.doesNotMatch(capture, pattern, why);
	}

	assertOrdered(
		capture,
		[
			'surface->Get_Buffer()',
			'Write_PNG_File(file, surface->Get_Width(), surface->Get_Height(), surface->Stride(), pixels)',
			'file.Delete();',
		],
		'the frame as presented is written out whole, and a failed one is not left behind',
	);

	for (const gone of [/Blit_From/, /Hide_Mouse/, /Show_Mouse/, /HiddenSurface/]) {
		assert.doesNotMatch(capture, gone, `a capture no longer needs ${gone.source}`);
	}

	assertOrdered(
		functionBody(source('code/gamedirs.cpp'), 'std::string Screenshot_Name(char const * filename)'),
		['Own_Folder_Name(ScreenshotsFolder, filename)'],
		'and the folder is made on every request, as it is for a saved game',
	);
});
