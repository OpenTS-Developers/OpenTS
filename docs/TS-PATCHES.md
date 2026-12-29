# ts-patches in OpenTS

This list shows what OpenTS does in place of each patch from [ts-patches](https://github.com/CnCNet/ts-patches), and which patches it doesn't have. If your mod was built with ts-patches, look here for features that you have to set up differently or that are missing. ts-patches is CnCNet's set of patches for the executable of Tiberian Sun 2.03. The CnCNet client, Dawn of the Tiberium Age (DTA), Twisted Insurrection (TI), Tiberian Odyssey (TO), Fading Dusk (FD), Second Dawn (SD), Tiberian Sun: Aftermath (TSA), Tiberian Sun: Rubicon and other mods build their executables from it. The list is based on commit [`ea81a116`](https://github.com/CnCNet/ts-patches/tree/ea81a1163bd270923a1d96735a278a5631e297aa).

Many people wrote these patches. dkeeton, Rampastring, FunkyFr3sh, CCHyper, Bittah Commander, Crimsonum, AlexB, ZivDero, E1Elite and hifi made the most commits. The change note of each port credits the author of its patch.

Each row is about one change. A file that changes several things has several rows, sometimes in different sections. If a patch only applied to some products, or needed a setting in `SUN.INI` or in `SPAWN.INI`, the launch file of the client, the row says so. Patches that were never built, never turned on or only for debugging are only listed if OpenTS did something about them or still plans to. Build scripts, helper code and macros aren't listed.

The column **In OpenTS** starts with one of these words:

| Word | Meaning |
| --- | --- |
| Ported | OpenTS does the same as the patch, and settings have the same names. |
| Reworked | OpenTS has the same feature or fix, but it works differently: it has another setting, applies in more or fewer cases, or fixes the cause of the problem. The row says what is different. |
| Replaced | OpenTS doesn't need the patch, because it has another feature for this. |

The links go to the change notes, or to a page of the manual or the source code if there is no change note.

## Crashes and bugs

| ts-patches file | What it did | In OpenTS |
| --- | --- | --- |
| `buildingtype_initialization.asm` | Cleared unset animation and voxel settings of buildings, which are part of the checksum in network games. | Ported. [building-animation-initialization] |
| `buildlimit_fix.asm` | Stopped counting a unit in production twice toward a positive `BuildLimit`, so that players can queue as many as the limit allows. | Ported. [build-limit-queue-count] |
| `whiteboy_cameo_bugfix.asm` | Blocked a 76th cameo in a sidebar column, which overwrote other memory. | Reworked: a column has space for 225 cameos. Any others are missing. [sidebar-strip-capacity] |
| `high_res_crash.asm` | Limited the sidebar to 19 rows of cameos at high resolutions to prevent a crash. | Reworked: the sidebar shows up to 60 rows. [sidebar-slot-ceiling] |
| `isomappack5_limit_extend.asm` | Increased the space for reading the terrain of a map from 640×400 to 1024×768. | Reworked: the space depends on the terrain data of the map. [isomappack5-decoding-capacity] |
| `tileset255_bridgerepairfix.asm` | Stopped tile set 255 and later ones from overwriting the bridge data, which made some bridges impossible to repair. | Reworked: the number of tile sets has no limit. [tileset-lookup-capacity] |
| `destroytrigger_crash.asm` | Stopped the Destroy Trigger action from reading past the end of the trigger list. | Reworked: triggers and tags are removed at the end of the frame. [destroy-trigger-deferred] |
| `minimum_burst.asm` | Treated `Burst=0` as 1 to prevent a division by zero. | Ported, for all values below 1. [minimum-weapon-burst] |
| `fix_burst_exploit.asm` | Continued a partly fired burst when the player canceled the attack and ordered it again. | Reworked: the unit continues the burst if it gets a target before its reload time is over. [partial-burst-target-loss] |
| `crate_patches.asm` | Made armor crates multiply the armor by their value instead of dividing it. | Ported: a value of `2` now halves the damage. Check your mod for values below 1, which now increase it. [armor-crate-multiplier] |
| `no_crate_respawn_with_crates_disabled.asm` | Stopped replacing crates when the game option Crates was off. The patch checked this option instead of the rules. | Reworked: both the game option and `[MultiplayerDefaults] Crates` in the rules have to be on. [crate-pickup-replacement-option] |
| `reveal_crate_reshroud.asm` | In TI and TO, stopped a second reveal crate from covering the map with shroud again when the player had already revealed all of it. | Ported. [reveal-crate-idempotent] |
| `fix_allied_decloaking.asm` | Stopped the sensors of allies from uncloaking buildings. | Ported. [allied-sensor-cloaking] |
| `fix_unitclass_can_enter_cell_ignoring_terraintype_immunity.asm` | Stopped vehicles from firing forever at terrain objects with `Immune=yes` in their way. | Ported. [immune-terrain-pathing] |
| `carryall_click_under_glitch.asm` | Allowed aircraft to land on a cell that is the destination of another aircraft, so that enemies can't block a carryall. | Reworked: the destination still blocks the cell for aircraft of the same player and of mutual allies. [hostile-aircraft-landing-reservations] |
| `fix_depot_explosion_glitch.asm` | Made a vehicle that stopped where it can't stand, such as on a service depot, move away instead of being destroyed. | Reworked: only works if there is a building in the cell. On terrain that it can't enter, the vehicle is still destroyed. [depot-vehicle-no-longer-explodes] |
| `hp03.asm` | Fixed transport aircraft that didn't land after a move order to their own cell. | Ported. [aircraft-landing-move-completion] |
| `airtransport_undeployable_on_helipads.asm` | Stopped aircraft from unloading passengers onto a helipad or another building, where they were lost. | Ported. Passengers that find no room also stay in the aircraft. [aircraft-unload-building-guard] |
| `aircraft_not_reloading_fix.c` | Made landed aircraft without ammo ignore attack orders, so that they continue to reload. | Ported. [aircraft-zero-ammo-fire-orders] |
| `jj_barracks_glitch_fix.asm` | Made new jumpjet infantry ignore orders until it had left the barracks. | Reworked: jumpjet infantry that flies to its rally point no longer blocks the barracks. [jumpjet-factory-exit] |
| `harvester_block_ref_exploit.asm` | Only let harvesters enter refineries of mutual allies. | Ported. [mutual-refinery-docking] |
| `c4_repairable_fix.asm` | Only allowed C4 on buildings with `Repairable=yes`. | Ported. [c4-repairability] |
| `fix_houseclass_checksws_crash.asm` | Fixed a crash with superweapons when a map was unloaded or restarted. | Ported. [superweapon-teardown-player-guard] |
| `fix_infantryclass_take_damage_null_warhead_crash.asm` | Fixed a crash when infantry was damaged without a warhead. | Ported. [infantry-null-warhead] |
| `voxelanim_damage_bug.asm` | Stopped voxel debris from reducing the `Damage` of its type with each hit. | Ported. [voxel-debris-damage-isolation] |
| `voxelanim_damage_bug.asm` | Made voxel debris without a warhead do no damage. | Ported. [voxel-debris-null-warhead] |
| `ionstorm_jumpjet_crash.asm` | Fixed a crash when an ion storm destroyed a jumpjet in the air. | Ported. [ion-storm-jumpjet-destruction] |
| `fix_building_damage_state_crash.asm` | Skipped an animation update that could crash the game when a building became damaged. | Reworked: the crash is fixed. It happened when an animation damaged its own building and was replaced because of that. [damaging-building-animation-crash] |
| `IonBlastClass_crash.asm` | Turned off the shock wave of the ion cannon, because it could crash the game. | Reworked: the crash is fixed. As before, the shock wave is only visible at the highest detail level. [ion-blast-edge-sampling], [ion-blast-edge-coverage] |
| `laser_draw_it_crash.asm` | Turned off laser waves, because they could crash the game. | Reworked: the crash is fixed. As before, the waves are only visible at the highest detail level. [laser-wave-edge-writes] |
| `hp03.asm` | Changed the drawing of the disruptor's wave to prevent a crash. | Reworked: the wave is drawn as in the original game, without the crash at the edge of the screen. [sonic-wave-edge-sampling], [sonic-wave-edge-coverage] |
| `hp03.asm` | Fixed the colors of the cameo over a factory that a spy had entered. | Ported. [infiltrated-factory-cameo-palette] |
| `minimap_crash.asm` | Removed units and buildings that aren't on the map from the radar to prevent a crash. | Ported. Why they are sometimes still on it is unknown. [limbo-radar-tracking] |
| `tiberium_on_slope_crash.asm` | Made Tiberium and veins invisible on all slopes except the four simple ones. | Reworked: Tiberium is only invisible if its SHP has no frame for the cell. [tiberium-overlay-frame-validation] |
| `tiberium_stuff.asm` | Treated `Power=0` as `Power=1` in Tiberium chain reactions. | Reworked: with `Power=0`, the chain reaction does no damage and has no animation. [zero-power-tiberium-chain-reactions] |
| `tiberium4_blocks_infantry.asm` | Removed the hardcoded rule that infantry can't walk on overlays 27–38. | Reworked: the land type determines this for all Tiberium overlays. [tiberium-infantry-passability] |
| `veterancy_from_allies.asm` | Gave no experience for destroying something of a player whom the attacker had as an ally. | Reworked: what counts is whether the owner of the destroyed unit or building has the attacker as an ally. This only matters for one-way alliances. [allied-kill-veterancy] |
| `veterancy_crate_check_trainable.asm` | Stopped veteran crates from promoting units and buildings with `Trainable=no`. | Ported. [trainable-veterancy-crates] |
| `fix_mission_restart_difficulty_bug.asm` | Restored the chosen difficulty level when a mission was restarted. | Ported. [mission-restart-difficulty] |
| `fix_mouse_not_found_error.asm` | Removed the error at the start when Windows didn't report a mouse. | Ported. [mouse-presence-startup-check] |
| `flickering_shadow_fix.asm` | Stopped the shadow of a vehicle from blinking while the vehicle flashed. | Ported. [flashing-voxel-shadow] |
| `fix_score_logging_typo.asm` | Corrected `Losser` to `Loser` in the scores in the debug log. | Ported. [mpscore.cpp](../code/mpscore.cpp) |
| `random_loop_delay.asm` | Made the random delay between animation loops the same for all players. | Ported. [anim-loop-delay-sync] |
| `singleplayer_objects_on_multiplayer_map_crash.asm` | Outside of missions, skipped the units, buildings and triggers of a map that belong to `GDI` or `Nod`. | Reworked: they are skipped if their owner isn't in the match. [scenario-object-owner-resolution] |
| `multiplayer_units_placing.asm` | Fixed vehicles on a map following the wrong vehicle when starting units were created before the ones of the map. | Reworked: the follower number of a vehicle always means a line in `[Units]` of the map, whatever was created before. [scenario-object-owner-resolution] |
| `spawner/spawner.asm` | Fixed a crash on maps with an empty `[Units]` section when there were starting units. | Reworked: follower numbers only mean lines in `[Units]` of the map, so an empty section has no followers. [scenario-object-owner-resolution] |
| `spawner/spawner.asm` | Ended a skirmish when all remaining players were allied, without counting passive houses such as Neutral. | Ported. [skirmish-ends-past-passive-houses] |
| `scriptaction4.asm` | Made the team mission Move To Cell work with the cell numbers of newer maps. | Reworked: the map's `NewINIFormat` determines how the number is read. [move-to-cell-encoding] |
| `briefing_restate_map_file.asm` | Made Restate Briefing prefer the briefing in the map to the one in the mission file. | Reworked: it shows the briefing from the start of the mission. [restate-briefing-fallback] |
| `nco_bug_fix.asm` (never built) | Tried to stop EVA from repeating "New construction options". | Reworked: this is fixed. A cameo only appears if one of the player's factories can build it. [cameo-needs-a-factory] |

## Gameplay

| ts-patches file | What it did | In OpenTS |
| --- | --- | --- |
| `crate_patches.asm` | Let units and buildings get the bonus of armor and firepower crates more than once. | Reworked as the options `ArmorCrateStacks` and `FirepowerCrateStacks`, which are off by default. [stacking-crate-upgrades] |
| `dta_hacks.asm`, `fd_hacks.asm` | Made money crates give exactly the amount in the rules, without a random extra amount. | Reworked as the option `CrateMoneyBonus`. Set it to `0` for the exact amount. [crate-money-bonus] |
| `multiple_factory_hack.asm` | Reduced the build time further with each extra factory, as in Red Alert 2. In TI, FD, SD, TSA and the client, factories that cost less than 1000 or 2000 credits gave a smaller bonus. | Reworked: uses the formula of Red Alert 2, with `MultipleFactoryCap` from Vinifera. The cost of the factory has no effect. [multiple-factory-bonus] |
| `multi_engineer_ignore_neutral.asm` | Let one engineer capture a building of Neutral, even with Multi Engineer. | Ported. [multi-engineer-neutral-capture] |
| `guard_mode_patch.asm` | Made units on guard choose a new target instead of chasing one out of range. | Ported. [guard-target-reacquisition] |
| `guard_mode_patch2.asm` | Made all units except aircraft guard where they are after a Stop order. | Ported. [stop-holds-position] |
| `guard_mode_patch2.asm` | Made units guard where they are after a Guard order, not at their destination. | Ported. [guard-command-scope] |
| `harvesters_autoharvest.asm` | Made new harvesters start harvesting when they left the factory. | Ported. [harvester-goes-to-work] |
| `harvesters_guardcommand.asm` | Made the Guard order send harvesters to work. | Ported. [guard-command-scope] |
| `smarter_harvesters.asm` | Made harvesters compare busy and free refineries of all types in their `Dock` list. | Reworked: harvesters compare how long driving and waiting take for each refinery. [refinery-by-trip-cost] |
| `smarter_harvesters.asm` | Made harvesters go back to harvesting when they lost the refinery that they were driving to. | Reworked: this also works for vein harvesters. [harvester-refinery-lost-on-the-way] |
| `aircraft_repair.asm` | Let aircraft use every building that can repair aircraft. | Ported. [aircraft-repair-capability] |
| `manual_aim_sams.asm` | With `AimableSams` in the launch file, let players choose the targets of air defenses. | Reworked: players can always order air defenses to attack an aircraft in range. [aimable-anti-air-defenses] |
| `allow_crate_overlay_in_multiplayer.asm` | In DTA and Rubicon, kept the crates of a map in multiplayer. | Ported. The game option Crates only applies to random crates. [map-crates-in-every-game-type] |
| `attack_neutral_units.asm` | Stopped units from automatically attacking buildings whose weapon has no range. | Reworked: only for neutral units and buildings, which units ignore even with `AttackNeutralUnits` if their weapon has no range. Units still attack such buildings of other players. [attack-neutral-units] |
| `spy_fix.asm` | Limited the effects of a spy to its owner, instead of everyone with the same country. | Ported. [spy-marks-its-own-house] |
| `spy_fix.asm` | Let the AI see through disguises. | Reworked: set `AIDetectDisguise` for the AI or `DetectDisguise` for a single type. Both are off by default. [disguise-detection] |
| `no_charge_power_needed.asm` | Let weapons with `Charges=yes` fire during low power. | Ported. As in the patch, buildings with `Powered=yes` that use power still can't fire. [charging-defenses-through-low-power] |

## AI

| ts-patches file | What it did | In OpenTS |
| --- | --- | --- |
| `fix_100_unit_bug.asm` | Raised the limit for AI production from 100 types of vehicles and infantry to 1000. | Reworked: the number of types has no limit, even for aircraft. [ai-production-type-capacity] |
| `fix_ai_retaliating_against_its_own_stuff.asm` | Stopped AI teams from attacking allies that damaged them, and getting stuck. | Ported. [allied-team-retaliation] |
| `fix_ai_unit_scatter_for_factories_without_weaponsfactory.asm` | Made vehicles of the AI leave a factory with `WeaponsFactory=no`. | Ported. [ai-vehicle-factory-exit-navigation] |
| `spawner/spawner.asm` | Made the AI ignore its allies when it chooses its first enemy. | Ported. [first-enemy-skips-allies] |
| `multiplayer_ai_base_nodes.asm`, `spawner/spawner.asm` | With `UseMPAIBaseNodes` in the launch file, let the AI build the base plan for its starting position, as in a mission. | Reworked: the map turns this on with `[Basic] UseMPAIBaseNodes`. [spawn-house-base-nodes] |
| `smarter_firesale.asm` | Made an AI with 8 or more units keep one building when it sold its base. Each building counted as two units. This was meant for Short Game, but happened in all games. | Reworked: only in skirmish and multiplayer with Short Game. `FireSaleKeepThreshold` and `FireSaleStructureWeight` in `[AI]` set the numbers. The AI never keeps a deployed vehicle, which wouldn't prevent its defeat, and keeps nothing if it has a building that can't be sold. [short-game-fire-sale-keeps-a-structure] |

## More than two sides

| ts-patches file | What it did | In OpenTS |
| --- | --- | --- |
| `buildconst_harvesterunit_baseunit.asm` | Used all entries of `BuildConst`, `BuildRefinery`, `BuildWeapons` and `HarvesterUnit`, not only the first. | Ported. [construction-yard-whole-list], [economy-counts-whole-lists], [factory-ownership-whole-list], [pad-aircraft-whole-list], [crate-rescue-whole-lists], [harvester-truce-consistency] |
| `buildconst_harvesterunit_baseunit.asm` | Chose the harvester, refinery and war factory of each player by country. The first entry of `HarvesterUnit` with `Harvester=no` replaced `BaseUnit`. | Reworked: `BaseUnit` is a list too. Players get the entry of each list for the country that they act as. [base-unit-per-country], [role-lists-per-country], [house-acts-for-itself] |
| `buildconst_harvesterunit_baseunit.asm` | Made Center Base find Construction Yards from all types of MCVs. | Reworked: Center Base finds all buildings in `BuildConst` and prefers the primary one. [center-base-buildconst] |
| `sideindex_improvements_v2.asm` | Gave each country except `Neutral` and `Special` its own `ActsLike` number. | Reworked: players act as their own country, and `[Sides]` has to contain all sides. [house-acts-for-itself], [sides-declared-in-side-list], [side-base-building], [side-factory-prerequisite-planning], [lobby-side-entries-by-country], [ai-player-country-from-roster] |
| `sideindex_improvements_v2.asm` | Required a Construction Yard of one of the countries in `Owner` of a building, even if the list has several. | Reworked: OpenTS checks this too, unless `MultiMCV` is on. [sidebar-gated-by-yard-country], [multi-mcv-option] |
| `sideindex_improvements_v2.asm` | In an AI trigger, used the side field `N` for houses with an `ActsLike` of `N−1`, and 0 for everyone. | Reworked: the field is the position of the side in `[Sides]`. [ai-trigger-side-by-position] |
| Every product's `*_hacks.asm`, `spawner/spawner.asm` | Loaded the sidebar and EVA files for the player's country, not only for GDI or Nod. `SidebarHack` in the launch file did the same for the side that the client had set. | Reworked: the player's side depends on their country. [player-side-from-country], [side-roster-before-a-game] |
| `savegame.asm` | Kept the GDI or Nod interface of the player when a saved game was loaded. | Reworked: saved games contain the player's country and side. [player-side-from-country] |

## Modding options

| ts-patches file | What it did | In OpenTS |
| --- | --- | --- |
| `add_animation_to_factories_without_weaponsfactory.asm` | Played `ProductionAnim` on vehicle factories without `WeaponsFactory=yes`. | Reworked: it also plays on barracks. [production-anim-any-factory] |
| `allow_building_placement_over_overlay.asm` | In DTA, allowed buildings on overlays with `Insignificant=yes`, and changed the default for overlays to `Insignificant=no`. | Reworked: set `BuildableOver` on the overlay instead. It has no effect on walls. [buildable-overlays] |
| `prerequisites_refresh.asm` (never built) | Removed a cameo from the sidebar when the player lost a prerequisite. | Reworked as the option `RecheckPrerequisites`, which is off by default. It also cancels production. [recheck-prerequisites] |
| `freeunit_enhancements.asm` | Allowed infantry and aircraft in `FreeUnit`, and placed a free aircraft on its landing pad. | Reworked: `FreeUnit` can be a vehicle, infantry or an aircraft. [free-unit-any-kind] |
| `freeunit_enhancements.asm` | In all builds except the default one without a name, calculated refunds from `Cost` without the cost multipliers of the owner, and always gave players the free unit of a building. | Reworked: players always get the free unit, as in Vinifera. Refunds still include the multipliers, but `Soylent` can set a fixed refund. [free-unit-always-given], [soylent] |
| `horv_via_undeploysinto.asm` | Used the type in `UndeploysInto` as the look of an unloading harvester. | Reworked: the setting is `UnloadingClass`. [unloading-class] |
| `mechanics.asm` | Added infantry with `Mechanic` that repairs vehicles and aircraft. The setting replaced `Thief`. | Reworked: `Mechanic` and `OmniHealer` work as in Vinifera. `Thief` still works too. [healer-target-kinds] |
| `oil_derricks.asm` | Made a building pay `ProduceCashAmount` credits every 180 frames. `ICBMLauncher` no longer worked, because the patch used its place in memory. | Reworked: has the `ProduceCash` settings of Vinifera. `ICBMLauncher` still works. [produce-cash-buildings] |
| `vehicle_transports.asm` | In DTA, FD and SD, let transports with `IsVehicleTransport=yes` carry vehicles. | Reworked: also has `Size` and `SizeLimit` from Red Alert 2. [vehicle-transports] |
| `cloakstop_to_toobigforcarryalls.asm` | Turned `CloakStop` into `TooBigForCarryalls`. | Reworked: the setting is `Totable`. `CloakStop` still works as before. [totable] |
| `cloakstop_to_empimmunity.asm` | In TI, turned `CloakStop` into `EMPImmune`. | Reworked: the setting is `ImmuneToEMP`. `CloakStop` still works as before. [emp-immunity] |
| `remove_iscoredefender_emp_immunity.asm` | In DTA and TO, removed the EMP immunity of the Core Defender. | Reworked: set `ImmuneToEMP=no` on it. [emp-immunity] |
| `max_pip_counts.asm` | Raised the highest number of pips for ammo and passengers from 5 to 20. | Reworked: `MaxPips` sets the number for each type, for all kinds of pips. [pip-row-length] |
| `move_team_group_number.asm`, `team_number_position.asm` | Moved the control group number up, and in TI to the top right, so that it didn't cover the pips. | Reworked: eight settings in `[Pips]` of `UI.INI` with the names from Vinifera. By default, the numbers don't move. [group-number-offsets] |
| `scrap_metal_explosion.asm` | With `ScrapMetal` in the launch file, played `ScrapExplosion` instead of `Explosion`. Types without `ScrapExplosion` had no explosion. | Reworked: types without `ScrapExplosion` still use `Explosion`. Missions can turn this on in `[SpecialFlags]`. [scrap-debris] |
| `unit_self_heal_repair_step.asm` | Added `[General] UnitSelfHealRepairStep` for the health that self-healing restores in each step. | Reworked: has Vinifera's settings for step, time and limit. The one from ts-patches has no effect. [self-healing-settings] |
| `rules_process.asm` | Created the weapons in `[Weapons]` before all other types, and read `[Maximums]` from every rules file and map. | Ported for `[Weapons]`. `[Maximums]` is only read from `rules.ini`. [weapons-registration-list] |
| `tiberium_damage.asm`, `vinifera_unhardcode.asm` | Removed the hardcoded `Power=17` of the Tiberium type `Vinifera`. `vinifera_unhardcode.asm` in TI had no effect, because `tiberium_damage.asm` had already fixed this. | Ported. With the original rules, this type now has the `Power=20` from its section. [vinifera-tiberium-power] |
| `trigger_actions_extended.asm` | Added trigger actions 106–108 and 110–117: give credits, Short Game on and off, destroy a house, make the units and buildings attached to the trigger elite, Ally Reveal on and off, create an autosave, delete the attached units and buildings, a mission for all units, and a one-way alliance. | Ported with the same numbers. Give Credits can't reduce a house's money below zero, and Create Autosave also works when automatic saves are off. [cncnet-trigger-actions] |
| `text_triggers.c` | Let maps that the client started add or replace lines of the tutorial texts. | Reworked: all maps can do this. The lines only apply while that map is played. [map-local-tutorial-text] |
| `ts_hacks.asm`, `tsa_hacks.asm`, `ti_hacks.asm`, `to_hacks.asm`, `rubicon_hacks.asm`, `fd_hacks.asm`, `sd_hacks.asm` | Removed the hardcoded guard range and cost of `NAWALL` and `GAWALL`. | Reworked: these buildings use the values in the rules. [type-overrides-from-rules] |
| `ts_hacks.asm`, `tsa_hacks.asm`, `rubicon_hacks.asm`, `fd_hacks.asm`, `sd_hacks.asm` | Removed the hardcoded values of `GAFSDF`, `HMEC`, `155mm` and `ARTYHE`. | Reworked: all of them use the values in the rules. [type-overrides-from-rules], [multiplayer-weapon-overrides-from-rules] |
| Every product's `*_hacks.asm` | Gave Tiberium with `Image=2` twelve growth stages instead of one. | Ported. [tiberium-overlay-variety-bounds] |
| `dta_hacks.asm`, `to_hacks.asm` | Drew SHP vehicles with `Facings=32` in 32 directions. With any other number, even 8, they always had the same facing. | Reworked: SHP vehicles can have 8, 16, 32 or 64 facings. [more-shape-facings] |
| `new_armor_types.c`, `new_armor_types_s.asm` (never built) | Tried to add up to 64 armor types with `[ArmorTypes]`. | Reworked: `[ArmorTypes]` adds armor types without a limit, as in Vinifera. [armor-types] |
| `tiberium_damage.asm` | Changed the damage that infantry takes from Tiberium to `Power` × 5 in DTA and `Power` ÷ 2 elsewhere. With `Power=0`, there was no damage. | Reworked: set `DamageToInfantry` on each Tiberium type, with `0` for no damage. The default is still `Power` ÷ 10, at least 1. [tiberium-infantry-damage] |

## Controls and interface

| ts-patches file | What it did | In OpenTS |
| --- | --- | --- |
| `factory_rallypoints.asm` | Made a normal click set the rally point. `AltToRally` restored the old controls. | Ported, including `AltToRally`. [rally-point-on-a-plain-click] |
| `alt_to_undeploy.asm` | With `MoveToUndeploy=no` in `SUN.INI`, required Alt to move or undeploy a building. | Reworked: factories that can undeploy do so with the force-move key, because a normal click sets their rally point. `AltToRally` swaps the two. [rally-point-on-a-plain-click] |
| `alt_scout_fix.asm` | Blocked rally points in the shroud for all factories except barracks. | Reworked: units that can't be ordered into the shroud ignore the rally point if it is still in the shroud when they leave the factory. [rally-point-into-shroud] |
| `no_guard_cursor_for_repair_vehicles.asm` | Showed the deploy cursor instead of the guard cursor when the player pointed at a selected repair vehicle. This also removed the guard cursor for repair vehicles that can't deploy. | Reworked: only applies to repair vehicles that can deploy. [deploy-cursor-on-a-repair-vehicle] |
| `no_insignificant_death_announcement.asm` | Stopped EVA from announcing the loss of insignificant units. | Ported. [insignificant-unit-loss-announcement] |
| `add_team_better.asm` | With `AddTeamStyle2=yes` in `SUN.INI`, let players add the whole selection to a control group with Shift and its number. | Reworked as ten Add To Team hotkeys, which have no default keys. [add-selection-to-team] |
| `center_team.asm` | With `DoubleTapInterval` in `SUN.INI`, moved the view to a control group when its key was pressed twice within this number of frames. It was off by default. | Reworked: always on, with a limit of half a second and no setting. [team-double-tap-centre] |
| `draw_all_action_lines.asm` | Showed lines to all queued destinations, and kept them visible while the player held the key for queued moves. | Reworked: `UI.INI` can also change their look, with Vinifera's settings. [action-lines-and-ui-ini] |
| `waypoint_enhancements.asm` | Let players close a loop of waypoints without Shift. | Ported. [waypoint-loop-plain-click] |
| `waypoint_enhancements.asm` | Made Delete Waypoint remove the last waypoint of a path. | Ported. [waypoint-delete-from-end] |
| `place_building_hotkey.c` | Added the hotkey `PlaceBuilding`, which picks up a finished building for placement. | Reworked: the hotkey is called `ManualPlace`, as in Vinifera. A line with `PlaceBuilding` in `KEYBOARD.INI` has no effect. [place-building-command] |
| `repeat_last_building_hotkey.c` | Added the hotkey `RepeatBuilding`, which queued the last building again that the player had started from the sidebar. | Reworked as four hotkeys for buildings, infantry, vehicles and aircraft. They repeat the last one that was finished. The name `RepeatBuilding` has no effect. [repeat-last-production] |
| `radar_event_hacks.asm` | Stopped finished units from changing where Goto Radar Event moves the view. | Ported. [radar-event-ignores-production] |
| `hotkeys.c` | Added a hotkey that removes one unit from the selection. | Ported. [selection-filter-commands] |
| `in-game_message_background.asm`, `hotkeys.c` | Added a background for messages, `TextBackgroundColor`, and a hotkey to turn it on and off. It was off by default. | Reworked: has the same setting, but no hotkey. The default is `12`, a black background. [chat-echo-and-background] |
| `hover_show_health.asm` | Showed the health bar under the mouse pointer, unless `HoverShowHealth=no` was set. The rank and the cross of healers were visible even without a selection. | Reworked: always on. `HoverShowHealth` has no effect. [hover-and-always-on-indicators] |
| `autosave.c` | Showed "Game Saved." after a multiplayer save, in builds without the spawner for the client. | Reworked: "Game saved." appears whenever the player saves. [save-confirmation-message] |
| `mouse_behavior.asm` | Added `DragDistance` for how far the mouse has to move to start a selection box. | Reworked: uses the drag distance of Windows. [band-select-drag-threshold] |
| `mouse_always_in_focus.asm` | With `MouseAlwaysInFocus`, the game continued in the background, with sound and input. | Reworked: with `SimulateWhileUnfocused`, missions and skirmish games continue in the background, without sound and input. [simulate-while-unfocused] |
| `disable_edge_scrolling.asm` | Added `DisableEdgeScrolling` to turn off scrolling at the edge of the screen. | Reworked: set `AutoScroll=no` or use the option in the menu. [edge-scrolling-option] |
| `no_options_menu_animation.asm` | Removed the opening animation of the dialogs during a game. | Reworked: a mod can add `reveal="none"` to the body of a screen's document. The screen then opens immediately and without a sound. [UI files](../manual/content/systems/ui-files.md) |
| `main_menu_cursor_bug.asm` | Stopped the graphical main menu from hiding and showing the cursor in every frame, which made it slow under Wine. | Ported. [grphmenu.cpp](../code/grphmenu.cpp) |
| `scrollrate_fix.asm` | Limited the scroll speed with `ScrollDelay`. | Replaced: the scroll speed is the same on every computer. [frame-rate-independent-scrolling] |
| `sidebar_cameo_sort.asm` | Sorted cameos by category and by their order in the rules. | Reworked: players can turn it off with `SidebarSorting=no`. `CameoSortOrder` and `SortCameoAsBaseDefense` in the rules change the order. [sidebar-cameo-ordering] |
| `briefing_screen_mission_start.asm` | Showed the difficulty level when a campaign mission started. `DifficultyName` in the launch file could rename it. | Ported. [mission-difficulty-message] |
| `briefing_screen_mission_start.asm` | Showed the text of the briefing at the start of every campaign mission. | Reworked: the text only appears if there is no briefing movie. [mission-start-briefing] |
| `basic_theme_fix.asm` | Went back to the normal music after the `Theme` of a map. | Ported. [scenario-theme-rotation] |
| Every product's `*_hacks.asm` | Turned `IsScoreShuffle` on by default. | Ported. [music-shuffle-default] |

## Multiplayer and launcher

| ts-patches file | What it did | In OpenTS |
| --- | --- | --- |
| `spawner/spawner.asm` | With `-SPAWN`, started the game that is in the client's `SPAWN.INI`, with its players, sides, colors, handicaps and alliances, and skipped the movies at the start. | Reworked, with the same file. If it has an error, OpenTS shows a message and closes instead of going to the menu. [client-driven-launch] |
| `spawner/spawner.asm` | Showed the loading screen that the client had set as `CustomLoadScreen`. | Ported. `CustomLoadScreenPos` also sets the position of the bars, and saved games contain both. [client-load-screen], [launch-load-screen-kept-in-save] |
| `spawner/spawner.asm` | With `DifficultyBasedAINames`, named AI players after their difficulty, from Hard AI to Ultimate AI. | Reworked: there are three names, Hard AI, Medium AI and Easy AI. [client-driven-launch] |
| `spawner/spawner.asm` | In DTA, set the global variables from `[GlobalFlags]` in the launch file at the start of each mission. | Reworked: works for all missions that a client starts, not only in DTA. [client-driven-launch] |
| `spawner/spawner.asm` | Wrote `mpstats.txt` after every game. | Reworked: only written after multiplayer matches that a client started, not after LAN games from the game's own menu. |
| `spawner/statistics.asm` | Wrote the statistics of each network match to `stats.dmp` for the client, including spectators, alliances, starting positions and a hash of the map. | Reworked: only written with `WriteStatistics` in the launch file. It doesn't contain observers or alliances, and has the position where each player really started. [match-statistics-file] |
| `spawner/selectable_spawns.asm` | Let players choose their starting positions. | Ported. [client-driven-launch] |
| `spawner/nethack.c` | Connected the players directly or through the tunnels of CnCNet. | Ported. [client-driven-launch] |
| `spawner/auto_ally_by_spawn_loc.c` | Allied the players in each group of starting positions. The map contained several sets of groups, and the client chose one. | Reworked: a map has `Allies` in `[Spawn1]`–`[Spawn8]`. The client can't choose between several sets. [spawn-house-alliances] |
| `spawner/build_off_ally.asm` | Let players build next to the base of a mutual ally. | Ported. [build-off-ally] |
| `spawner/spectators.asm` | Added spectators, who see the whole map. | Reworked as observers. [observer-seats-and-coach-mode] |
| `coach_mode.c` | Let defeated players see what their allies see. | Ported. [observer-seats-and-coach-mode] |
| `shared_control.c` | Was meant to let players share control of their units with an ally through the hotkey `GrantControl`, if the launch file had `SharedControl`. No build could turn it on. | Reworked: the ally can give all orders to the units, even those for special infantry abilities, which the patch left to the owner. Saved games contain who has shared control. It ends when the alliance ends, or when one of the two is defeated or leaves. [shared-control] |
| `spawner/protocol_zero.asm`, `spawner/protocol_zero_c.c` | Adjusted the network timing to the connection. | Replaced by the network timing of OpenTS. [adaptive-network-timing] |
| `gamespeed.asm` | Made the game speeds in missions and skirmish games work as in network games. | Ported. Fastest has no limit. [solo-pacing-matches-network] |
| `mpdebug.asm` (debug builds only), `hotkeys.c` | Made the network display of `-MPDEBUG` work at all resolutions, with a hotkey to turn it on and off. | Reworked: the display is at the bottom of the screen at all resolutions. There is no hotkey. |
| `short_connection_timeout.asm` | Reduced the time before a player who is stuck on the loading screen is removed from 60 to 40 seconds. | Reworked: the launch file sets `ConnTimeout` and `ReconnectTimeout`. [disconnect-and-reconnect-policy] |
| `recon_kick.asm` | With three or more players, removed a player whose game was out of sync and continued the match. | Replaced by the window for out-of-sync games. [out-of-sync-recovery] |
| `rage_quit.asm` | Made a player resign from a multiplayer match when they closed the window or pressed Alt+F4. | Ported. Both work like Abort. [disconnect-and-reconnect-policy] |
| `spawner/auto-surrender.asm` | Destroyed the base of a player who left, instead of giving it to the AI. Abort first made the player surrender. | Reworked: `AutoSurrender` sets what happens to this base. With Abort, the player leaves without surrendering. [disconnect-and-reconnect-policy] |
| `dont_replace_player_name_with_computer.asm` | With `AutoSurrender`, kept the name of a player after the AI had taken over. | Reworked: the name always stays. [disconnect-and-reconnect-policy] |
| `dont_save_without_all_players.asm`, `recon_kick.asm` | Blocked saving when a player had left. | Reworked: when a player has left, nobody can save for the rest of the match. [Saved games](../manual/content/formats/save-games.md) |
| `dont_save_without_all_players.asm`, `Hook_Main_Loop.c` | Saved multiplayer games at the end of the frame instead of in the middle. | Ported. [multiplayer-save-frame-boundary] |
| `spawner/random_map.asm` | Generated a random map if the map file asked for it. | Ported. [map-file-random-map] |
| `internet_cncnet.asm` | Replaced the Westwood Online button in the menu with a message about CnCNet. | Replaced: Westwood Online has been removed. [retire-westwood-online] |
| `hack_house_from_house_type.asm`, `trigger_actions_extended.asm` | In triggers, made houses 50–57 the players at starting positions 1–8. If nobody started at a position, it was the Neutral house. | Reworked: if nobody starts at a position, its triggers and teams don't exist. House 58 no longer makes the game read invalid data. [spawn-houses] |
| `multiplayer_units_placing.asm` | Let maps give units and buildings to the players at the starting positions, and loaded buildings that belong to the player at this computer. | Ported. [spawn-houses], [multiplayer-player-structures] |
| `reinforcements_player_specific.asm` | Let maps give teams and reinforcements to the players at the starting positions. | Ported. [spawn-houses] |
| `attack_neutral_units.asm` | Added `AttackNeutralUnits` to the launch file, which lets units automatically attack neutral units and buildings that have a primary weapon with a range. | Ported. [attack-neutral-units] |
| `auto_deploy_mcv.asm` | Added `AutoDeployMCV`, which deploys the MCVs at the start. | Ported. [auto-deploy-mcv] |
| `harvester_truce.asm` | Added `HarvesterTruce` to the launch file, which protected harvesters in all games that the client started. | Reworked: `HarvesterTruce` only works in multiplayer, not in skirmishes. [Launch file](../manual/content/formats/spawn-ini.md), [harvester-truce-consistency] |
| `hotkeys.c`, `chatallies.asm` | Added the hotkeys `ChatToAllies` and `ChatToAll`, on Backspace and Enter if these were free. Spectators wrote to other spectators instead of allies. Only the sender's computer checked who should get a message. | Reworked: the recipient's computer also checks this. The default keys are the same. [typed-chat-recipients] |
| `display_messages_typed_by_yourself.asm` | Showed players their own chat messages. | Ported. [chat-echo-and-background] |
| `hide_names_qm.asm` | Hid the names of the players on the radar and the loading screen in Quick Match. | Reworked: "Player N" appears instead of the name everywhere in the game. [quickmatch-hides-player-names] |
| `skip_score.c` | Skipped the score screen if the launch file or `SUN.INI` had `SkipScoreScreen`. | Reworked: `SkipScoreScreen` only works in the launch file. [client-score-screen] |
| `multiplayer_movies.asm`, `multiplayer_units_placing.asm` | Played the movies of missions in multiplayer. With `PlayMoviesInMultiplayer`, it also played those for a win or loss and kept the connection alive during movies. | Reworked: outside of campaigns, all movies need `PlayMoviesInMultiplayer`. A full-screen movie only ends early when all players have pressed Escape. [multiplayer-movies] |
| `log_more_oos.c`, `record_rng_func.asm`, `record_facing_changes_func.asm`, `record_tarcom_changes_func.asm`, `record_override_mission_func.asm`, `record_anim_constructor_func.asm` | Added the last events, random numbers, facings, targets, missions and animations to the file about an out-of-sync game. AI players were all called "Computer" in it. | Reworked as the out-of-sync report. AI players appear with their names. [out-of-sync-report] |

## Files, graphics and platform

| ts-patches file | What it did | In OpenTS |
| --- | --- | --- |
| `saved_games_in_subdir.asm` | Saved games in the folder `Saved Games`. | Ported. The game creates the folder, in the user folder if there is one. [saved-games-folder] |
| `Hook_Main_Loop.c`, `savegame.asm` | Saved campaigns automatically to five files in turn. In network games, the host saved. `AutoSaveGame` in the launch file set the interval. | Reworked: skirmishes are saved automatically too. In network games, the computers of all players save on the same frame. [autosave] |
| `screenshots_in_subdir.asm` | Saved screenshots in the folder `Screenshots`. | Ported. [screenshots-folder] |
| `write_jpg_png.c`, `spawner/auto_ss.asm` | With `UsePNG`, saved screenshots as PNG. | Reworked: screenshots are always PNG files. [screenshots-folder] |
| `scale_movie_fix.c`, `scale_movie_fix_hack.asm` | Scaled movies to the size of the screen without distorting them. | Reworked: with `StretchMovies`, a movie fills the screen as far as its proportions allow. [movie-aspect-fitting] |
| `load_more_movies.asm` | Loaded archives with movies up to `MOVIES03.MIX`. | Reworked: loads every `MOVIES*.MIX` in all folders that the game searches. [deployment-search-folders] |
| `disable_file_checks.asm` | Let the game start without the archives for maps and multiplayer. | Ported. [optional-map-and-multiplayer-archives] |
| `no_movie_and_score_mix_dependency.asm`, `disable_file_checks.asm`, `dta_hacks.asm`, `ti_hacks.asm`, `to_hacks.asm` | Let the game start without `SCORES.MIX` and the archives with movies. | Ported. [optional-score-and-movie-archives] |
| `no_sidecd_mix.asm` | Loaded the archive from each side's CD in all types of games, and let campaigns start without it. | Reworked: campaigns start without it, but only they load it. All types of games use the `SIDEC` and `SIDENC` archives. [optional-side-cd-archive] |
| `new_search_dir.asm` | Added the folders `MIX` and `INI`, where the game looks for files. | Reworked: a mod can set its folders in `OPENTS.INI`. [deployment-search-folders], [game-data-directory] |
| `dta_hacks.asm`, `ti_hacks.asm`, `to_hacks.asm` | Renamed the file with the player's options and the Firestorm files for rules, artwork, AI, campaigns and sounds, and in DTA the first palettes. | Reworked: a mod sets the names of these files in `OPENTS.INI`. [deployment-file-names] |
| `dta_hacks.asm`, `ti_hacks.asm`, `to_hacks.asm` | Renamed theaters and their archives. | Replaced: a mod lists its theaters in `[Theaters]`. [theaters-declared-in-rules] |
| `dta_hacks.asm`, `ti_hacks.asm`, `to_hacks.asm` | Renamed the archives and lists for sounds, sides, movies, the menu and multiplayer maps. | Replaced: a mod uses the original names for these files. The game reads every `*.PKT` and `MOVIES*.MIX`. |
| `no-cd_iran.asm`, `dta_hacks.asm`, and `no-cd_nyer.asm` and `no-cd_tfd.asm` (never built) | Removed the CD check. In DTA, it also removed the choice of a CD when a multiplayer map started. | Replaced: OpenTS has no CD check. [cd-search-path] |
| `no_blowfish_dll.asm` | Hid the error about a missing `BLOWFISH.DLL`. | Replaced: Blowfish is a part of OpenTS. [blowfish-in-binary] |
| `force_firestorm_installed.asm`, `new_search_dir.asm` | Made the game treat Firestorm as installed. | Replaced: Firestorm is installed if the game finds `FIRESTRM.INI`. [firestorm-detected-by-rules-file] |
| `video_mode_hacks.asm`, `remove_16bit_windowed_check.asm`, `graphics_patch.asm`, `force_conversion_type.c` | Used the resolution of the game in the menus and after a match, and avoided problems with color depths and surfaces in DirectDraw. | Replaced: OpenTS uses bgfx instead of DirectDraw. [bgfx-presenter] |
| `disable_max_windowed_mode.c`, `win8_compat-func.c` | Turned on compatibility options for DirectDraw. | Replaced: OpenTS uses bgfx instead of DirectDraw. [bgfx-presenter] |
| `disable_dpi_scaling.c` | With `DisableHighDpiScaling`, told Windows that the game is DPI-aware. | Reworked: the game is always DPI-aware. [bgfx-presenter] |
| `online_optimizations.asm` | Added a setting for how often the mouse cursor is updated. | Replaced: OpenTS has no timer for the mouse. |
| `fix_ear_blast.asm` | With `DisableScoreScreenAudio`, on by default, turned off all sound on DTA's multiplayer score screen because of a DirectSound bug. The sound of the score graph was always missing. | Replaced: OpenTS has its own audio engine. [audio-engine] |
| `debugging_help.asm` (debug builds only) | Allowed several copies of the game to run at the same time. | Reworked: the launch option `-MULTIINSTANCE` allows this in all builds. [multiple-instances-option] |
| `logger.asm` | Wrote a log file for each product. | Replaced by the debug log of OpenTS. [debug-log-console] |
| Every product's `*_hacks.asm` | Didn't look for `.MMT` and `.MMS` files when a tile set had a missing file. | Reworked: only theaters with `MMSuffix` do this. `TEMPERATE` and `SNOW` have `MMT` and `MMS` by default. To turn it off for them, set `MMSuffix` to an extension that none of your files have. [theaters-declared-in-rules] |

## Not ported

| ts-patches file | What it did | Why not |
| --- | --- | --- |
| `exception_catch.c` | Continued the game after 15 known crashes. | OpenTS writes a crash report instead, so that the cause of each crash can be fixed. [exception-handler] |
| `multi_engineer_ignore_neutral.asm` | Used the Multi Engineer option in campaigns too. | In OpenTS, Multi Engineer is only for multiplayer. [multi-engineer-neutral-capture] |
| `trigger_actions_extended.asm` | Added trigger action 109, which showed the difficulty level. | 109 creates a building, as in Vinifera. Maps with the old action get a building instead. [cncnet-trigger-actions] |
| `paradrop.asm` | Gave aircraft one round of ammo for every five passengers, rounded up. Aircraft that can't be selected or can't land, and camera aircraft, were no longer treated as loaned. | Paradrops will get a proper implementation. |
| `remove_ion_storm_effects.asm` | Removed all effects of ion storms in DTA. | Too much for a change in the engine. Single effects could become settings on request. |
| `change_projectile_degeneration_speed.asm` | Changed how fast projectiles in DTA get weaker. | Balance belongs in the rules. |
| `change_score_screen_music.asm` | Chose the music of DTA's score screen by side. | Belongs in the files of the mod. |
| Every product's `*_hacks.asm` | Changed the default of `WalkFrames` from 12 to 1. | A mod can set `WalkFrames` on each type. |
| Every product's `*_hacks.asm` | By mistake, overwrote `Jellyfish`, `LimpetDrone`, `MobileEMP` and `CoreDefender` of a vehicle with the height in `HalfDamageSmokeLocation`. | This was a bug. In OpenTS, these settings don't affect each other. |
| `vehicle_transports.asm` | In DTA, FD and SD, `DoubleOwned` no longer worked, because its place in memory was used for `IsVehicleTransport`. | In OpenTS, both `IsVehicleTransport` and `DoubleOwned` work. |
| `spawner/spawner.asm` | Stopped the AI from turning against humans who allied with each other. | Set `[AI] Paranoid=no` in the rules for the same result. |
| `record_rng_func.asm` | With `NoRNG`, made all random numbers from frame 10 on zero or the lowest possible value. | Changes the game and doesn't help to find a bug. The out-of-sync report contains the last random numbers. |
| `binkmovie/*` | Played a `.BIK` file instead of a `.VQA` if it and `BinkW32.dll` existed: full-screen in campaigns, on the radar in all games. `StretchMovies` scaled it, and it paused in the background. | OpenTS will not load the old Bink library. |
| `single-proc-affinity.c` | Ran the game on a single processor core. | This was for problems with the timing of DirectDraw, which OpenTS no longer uses. |
| `disable_alt_tab.c` | With `DisableAltTab`, blocked Alt+Tab, Alt+Esc, Ctrl+Esc and the Windows keys. | This changes the keyboard for all programs. |
| `spawner/auto_ss.asm`, `Hook_Main_Loop.c` | Took screenshots automatically in network games. | OpenTS has no use for them, and they show the player's screen without asking. |
| `no_window_frame.asm` | Could remove the frame of the window, and always did for a window as large as the desktop. | Not planned. Fullscreen is already a window without a border. |
| `mumblelink.c`, `spawner/auto_ally_by_spawn_loc.c` | Told Mumble which team the player is in. | Not planned. |
| `override_colors.c` | Let players replace the eight multiplayer colors on their own computer. | Not planned. For most purposes, the list in `[Colors]` is enough. |
| `debugging_help.asm` (debug builds only) | In LAN games, waited forever for a player who no longer responded. | `ReconnectTimeout` in the launch file sets how long the game waits, up to 9.6 minutes. [disconnect-and-reconnect-policy] |
| `spawner/spawner.asm` | Let `MultipleFactory` in the launch file replace the one in the rules. DTA's lobby uses it for the option Multiple Factory Bonus. | A client can write `[General] MultipleFactory` into the map that it creates. This works like in the rules. |
| `binkmovie/bink_asm_patches.asm` | Stopped Windows from drawing the game over a full-screen or radar movie during a mission, even over a VQA. | Not needed: in a window, the movie pauses while the window is moved or in the background, and the game doesn't appear over it. After a click back, it is black for a moment. |
| `laser_draw_it_crash.asm` | Drew lasers with their glow even at the lowest detail level, as a side effect of the patch for a crash. | The crash is fixed, so at the lowest detail level a laser is still a simple line. [laser-wave-edge-writes] |
| `radar_event_hacks.asm` | Told spectators when any player's base was attacked. | Not planned. |
| `hotkeys.c` (debug builds only) | Added the hotkey `MapSnapshot`, which saved the current game as a map file. | Not planned. |
| `spawn_arg_check.asm` | Only let the game start with `-SPAWN`. | This is up to the client. |
| `dta_hacks.asm`, `ti_hacks.asm`, `to_hacks.asm` | Gave the starting units of the AI the `Unload` mission instead of `Area Guard`. | With `Area Guard`, harvesters start harvesting and combat units defend the starting position. With `Unload`, combat units couldn't fire back until a team recruited them, and a mobile EMP would fire at the start. |
| `disable_intro_movie.asm` | Never played `INTRO.VQA`, the movie before the first mission of a campaign and in the main menu. | A mod can leave out the file. OpenTS plays `INTR<n>.VQA`, with the `CD` number of the campaign, and otherwise `INTRO.VQA`. If a movie is missing, it is skipped. |
| `only_the_host_may_change_gamespeed.asm` (never built) | Only let the host change the game speed. | Not planned. No product had it. |
| `allow_selling_undeployable_sensorarray.asm` (never built) | Let players sell a building with `SensorArray=yes` and `UndeploysInto`. Before, it undeployed instead. | Not planned. No product had it. |
| `shared_control.c` | Let observers select everything of all players, even with a selection box, and see the lines of orders. | Not planned. In OpenTS, observers can click on the units and buildings of all players to look at them, but can't give orders. [observers](../manual/content/systems/observers.md) |
| `gamespeed.asm` | Raised the frame rates of network games. From Fastest to Slowest, games started by the client had 60, 55, 45, 40, 30, 20 and 15 frames per second. In other network games, Faster had 55. | Not planned for now. Network games still have the original 60, 45, 30, 20, 15, 12 and 10. |
| `cache_alot.asm` | Loaded most archives into memory, including `CONQUER.MIX` and those for sounds, EVA, music and the sidebar, to avoid reading from the disk during a battle. | Windows already keeps recently read files in memory. ts-patches removed this from its builds for Vinifera, and no longer did it for the `SIDECD` archives after it broke the background of the map selection. |

## Belongs in mod data

These patches change values for single products. OpenTS has the original values. The last column says what a mod can set instead, if there is a setting.

| ts-patches file | What it did | In OpenTS |
| --- | --- | --- |
| `dta_hacks.asm`, `to_hacks.asm` | Turned off the text on cameos and the action lines by default. | Set `SidebarCameoText=no` and `UnitActionLines=no` in the file with the player's options. |
| `dta_hacks.asm`, `ti_hacks.asm`, `to_hacks.asm` | Limited the tech level to 7 in the menus for network and modem games. DTA also had 7 as the default, but the rules replaced it at the start. | `[MultiplayerDefaults] TechLevel` in the rules sets the default. For the limit, remove `data-attr-max="techmax"` from the slider in your own `netgame.rml` and `skirmish.rml`, and set its `max` to the limit. `TechLevel` must not be higher than this. [UI files](../manual/content/systems/ui-files.md) |
| Every product's `*_hacks.asm`, `res/` | Replaced the title of the window, the error message about `Language.dll`, the icon, the cursor and the text for internal errors with the product's own. | Replace `cursor.png` for the mouse pointer in the menus, and add an `icon.png` for the window. The title and error messages have no setting yet. [UI files](../manual/content/systems/ui-files.md) |
| `ti_hacks.asm`, `to_hacks.asm` | Changed the name of the file with the credits, and in TI their music. | No setting yet. |
| `dta_hacks.asm`, `ti_hacks.asm`, `to_hacks.asm` | Removed the sound of opening dialogs and the glow at the edges of dialogs and buttons. | To change the glow, replace `glow.png` or `kit.rcss`. The sound belongs to the opening animation. Set `reveal="none"` in the document of a screen to turn both off. [UI files](../manual/content/systems/ui-files.md) |
| `dta_hacks.asm`, `ti_hacks.asm`, `to_hacks.asm` | Changed the color of the frames around controls in dialogs, and in TI and TO the color of lists. | Change the controls in your own `kit.rcss`. [UI files](../manual/content/systems/ui-files.md) |
| `ingame_ui_text_color.asm` | In DTA, colored the text of the menus during a game by side. | Set the color for each side in `side-<name>.rcss`. [UI files](../manual/content/systems/ui-files.md) |
| `briefing_screen_mission_start.asm` | Made the text of the briefing blue for side 2 and red for side 3. | Set the color for each side in `side-<name>.rcss`. The original `side-gdi.rcss` and `side-nod.rcss` are examples. [UI files](../manual/content/systems/ui-files.md) |
| `dta_hacks.asm`, `tsa_hacks.asm` | Used `BRIEFING.PCX` instead of `SCORE.PCX` as the background of Restate Briefing. | Set `decorator: image(briefing.pcx)` on `#frame` in your own `restate.rcss`. For a single side, add a rule for `body[data-model="restate"] #frame` to its style sheet. [UI files](../manual/content/systems/ui-files.md) |
| `dta_hacks.asm`, `to_hacks.asm` | Made the selection box of the Core Defender two cells wide and 100 leptons high instead of one cell and 700. | No setting yet. |
| `ts_hacks.asm`, `tsa_hacks.asm`, `rubicon_hacks.asm`, `fd_hacks.asm`, `sd_hacks.asm` | Changed the color of the selection box for units and buildings with a limpet drone. | No setting yet. |
| `ti_hacks.asm` | Drew the selection box of buildings and Core Defenders in color 124 of the palette instead of white. | No setting yet. |
| `dta_hacks.asm`, `ti_hacks.asm`, `rubicon_hacks.asm` | Changed how far cluster weapons scatter, and in DTA how often projectiles can bounce. | No setting yet. |
| `dta_hacks.asm`, `ti_hacks.asm`, `rubicon_hacks.asm` | Changed the speeds of subterranean units. | No setting yet. |
| `dta_hacks.asm` | Drew Tiberium with the theater palette and the lighting of the cell instead of its `Color`. | No setting yet. |
| `rubicon_hacks.asm` | Created the trails of projectiles every 2 frames instead of every 3. | No setting yet. |
| `ti_hacks.asm`, `rubicon_hacks.asm` | Repeated the warning about an ion storm every 334 frames instead of every 225. | No setting yet. |
| `ti_hacks.asm` | Used `CLIFX1`–`CLIFX3` as the animations of collapsing cliffs. | No setting yet. |
| `ti_hacks.asm` | Put `DP1` and `DP2` into drop pods instead of `E1` and `E2`. | No setting yet. |

## Still open

| ts-patches file | What it did | What is needed |
| --- | --- | --- |
| `score_screen_player_always_on_left.asm` | In DTA, always showed the player's losses on the left of the score screen after a mission. | A decision. In the original game, players of the first side are already on the left. Only the original Nod campaign and new sides would change. |
| `ai_target_emp_like_multimissile.asm`, `ai_target_droppods_like_multimissile.asm` | Made the AI use EMP and drop pod superweapons against enemies. | A rework of the superweapons. |
| `extra_difficulty.asm` | In DTA and Rubicon, added four easier difficulty levels, and `AINormal` only for the AI. | Waiting for a request. |
| `chat_ignore.c`, `spawner/spawner.asm` | Let players ignore chat by player color, except for a fixed list of phrases for coordination. | A proper feature with its own interface, and a reliable way to recognize a player. |
| `sidebar.c`, `show_stats.c`, `response_time_func.asm`, `new_events_s.asm`, `high_res_crash.asm`, `hotkeys.c` | Showed a panel under the sidebar, set by `InfoPanel` and changed with a hotkey: time, frame rate, actions per minute and score rate, values of the selected unit or building, and latency and packet loss of each player. | A design for the panel. |
| `hotkey_help.c` | Showed a list of the hotkeys. | A design. The list would come from the game's list of hotkeys. |
| `dump_globals.asm` | Wrote the 50 global variables to the debug log after a `Global variables:` line when the player won. DTA's version of the XNA client reads them to unlock missions that depend on one. CnCNet's own version doesn't. | A client that needs it. |

[action-lines-and-ui-ini]: ../manual/changes/action-lines-and-ui-ini.md
[adaptive-network-timing]: ../manual/changes/adaptive-network-timing.md
[add-selection-to-team]: ../manual/changes/add-selection-to-team.md
[ai-player-country-from-roster]: ../manual/changes/ai-player-country-from-roster.md
[ai-production-type-capacity]: ../manual/changes/ai-production-type-capacity.md
[ai-trigger-side-by-position]: ../manual/changes/ai-trigger-side-by-position.md
[ai-vehicle-factory-exit-navigation]: ../manual/changes/ai-vehicle-factory-exit-navigation.md
[aimable-anti-air-defenses]: ../manual/changes/aimable-anti-air-defenses.md
[aircraft-landing-move-completion]: ../manual/changes/aircraft-landing-move-completion.md
[aircraft-repair-capability]: ../manual/changes/aircraft-repair-capability.md
[aircraft-unload-building-guard]: ../manual/changes/aircraft-unload-building-guard.md
[aircraft-zero-ammo-fire-orders]: ../manual/changes/aircraft-zero-ammo-fire-orders.md
[allied-kill-veterancy]: ../manual/changes/allied-kill-veterancy.md
[allied-sensor-cloaking]: ../manual/changes/allied-sensor-cloaking.md
[allied-team-retaliation]: ../manual/changes/allied-team-retaliation.md
[anim-loop-delay-sync]: ../manual/changes/anim-loop-delay-sync.md
[armor-crate-multiplier]: ../manual/changes/armor-crate-multiplier.md
[armor-types]: ../manual/changes/armor-types.md
[attack-neutral-units]: ../manual/changes/attack-neutral-units.md
[audio-engine]: ../manual/changes/audio-engine.md
[auto-deploy-mcv]: ../manual/changes/auto-deploy-mcv.md
[autosave]: ../manual/changes/autosave.md
[band-select-drag-threshold]: ../manual/changes/band-select-drag-threshold.md
[base-unit-per-country]: ../manual/changes/base-unit-per-country.md
[bgfx-presenter]: ../manual/changes/bgfx-presenter.md
[blowfish-in-binary]: ../manual/changes/blowfish-in-binary.md
[build-limit-queue-count]: ../manual/changes/build-limit-queue-count.md
[build-off-ally]: ../manual/changes/build-off-ally.md
[buildable-overlays]: ../manual/changes/buildable-overlays.md
[building-animation-initialization]: ../manual/changes/building-animation-initialization.md
[c4-repairability]: ../manual/changes/c4-repairability.md
[cameo-needs-a-factory]: ../manual/changes/cameo-needs-a-factory.md
[cd-search-path]: ../manual/changes/cd-search-path.md
[center-base-buildconst]: ../manual/changes/center-base-buildconst.md
[charging-defenses-through-low-power]: ../manual/changes/charging-defenses-through-low-power.md
[chat-echo-and-background]: ../manual/changes/chat-echo-and-background.md
[client-driven-launch]: ../manual/changes/client-driven-launch.md
[client-load-screen]: ../manual/changes/client-load-screen.md
[client-score-screen]: ../manual/changes/client-score-screen.md
[cncnet-trigger-actions]: ../manual/changes/cncnet-trigger-actions.md
[construction-yard-whole-list]: ../manual/changes/construction-yard-whole-list.md
[crate-money-bonus]: ../manual/changes/crate-money-bonus.md
[crate-pickup-replacement-option]: ../manual/changes/crate-pickup-replacement-option.md
[crate-rescue-whole-lists]: ../manual/changes/crate-rescue-whole-lists.md
[damaging-building-animation-crash]: ../manual/changes/damaging-building-animation-crash.md
[debug-log-console]: ../manual/changes/debug-log-console.md
[deploy-cursor-on-a-repair-vehicle]: ../manual/changes/deploy-cursor-on-a-repair-vehicle.md
[deployment-file-names]: ../manual/changes/deployment-file-names.md
[deployment-search-folders]: ../manual/changes/deployment-search-folders.md
[depot-vehicle-no-longer-explodes]: ../manual/changes/depot-vehicle-no-longer-explodes.md
[destroy-trigger-deferred]: ../manual/changes/destroy-trigger-deferred.md
[disconnect-and-reconnect-policy]: ../manual/changes/disconnect-and-reconnect-policy.md
[disguise-detection]: ../manual/changes/disguise-detection.md
[economy-counts-whole-lists]: ../manual/changes/economy-counts-whole-lists.md
[edge-scrolling-option]: ../manual/changes/edge-scrolling-option.md
[emp-immunity]: ../manual/changes/emp-immunity.md
[exception-handler]: ../manual/changes/exception-handler.md
[factory-ownership-whole-list]: ../manual/changes/factory-ownership-whole-list.md
[firestorm-detected-by-rules-file]: ../manual/changes/firestorm-detected-by-rules-file.md
[first-enemy-skips-allies]: ../manual/changes/first-enemy-skips-allies.md
[flashing-voxel-shadow]: ../manual/changes/flashing-voxel-shadow.md
[frame-rate-independent-scrolling]: ../manual/changes/frame-rate-independent-scrolling.md
[free-unit-always-given]: ../manual/changes/free-unit-always-given.md
[free-unit-any-kind]: ../manual/changes/free-unit-any-kind.md
[game-data-directory]: ../manual/changes/game-data-directory.md
[group-number-offsets]: ../manual/changes/group-number-offsets.md
[guard-command-scope]: ../manual/changes/guard-command-scope.md
[guard-target-reacquisition]: ../manual/changes/guard-target-reacquisition.md
[harvester-goes-to-work]: ../manual/changes/harvester-goes-to-work.md
[harvester-refinery-lost-on-the-way]: ../manual/changes/harvester-refinery-lost-on-the-way.md
[harvester-truce-consistency]: ../manual/changes/harvester-truce-consistency.md
[healer-target-kinds]: ../manual/changes/healer-target-kinds.md
[hostile-aircraft-landing-reservations]: ../manual/changes/hostile-aircraft-landing-reservations.md
[house-acts-for-itself]: ../manual/changes/house-acts-for-itself.md
[hover-and-always-on-indicators]: ../manual/changes/hover-and-always-on-indicators.md
[immune-terrain-pathing]: ../manual/changes/immune-terrain-pathing.md
[infantry-null-warhead]: ../manual/changes/infantry-null-warhead.md
[infiltrated-factory-cameo-palette]: ../manual/changes/infiltrated-factory-cameo-palette.md
[insignificant-unit-loss-announcement]: ../manual/changes/insignificant-unit-loss-announcement.md
[ion-blast-edge-coverage]: ../manual/changes/ion-blast-edge-coverage.md
[ion-blast-edge-sampling]: ../manual/changes/ion-blast-edge-sampling.md
[ion-storm-jumpjet-destruction]: ../manual/changes/ion-storm-jumpjet-destruction.md
[isomappack5-decoding-capacity]: ../manual/changes/isomappack5-decoding-capacity.md
[jumpjet-factory-exit]: ../manual/changes/jumpjet-factory-exit.md
[laser-wave-edge-writes]: ../manual/changes/laser-wave-edge-writes.md
[launch-load-screen-kept-in-save]: ../manual/changes/launch-load-screen-kept-in-save.md
[limbo-radar-tracking]: ../manual/changes/limbo-radar-tracking.md
[lobby-side-entries-by-country]: ../manual/changes/lobby-side-entries-by-country.md
[map-crates-in-every-game-type]: ../manual/changes/map-crates-in-every-game-type.md
[map-file-random-map]: ../manual/changes/map-file-random-map.md
[map-local-tutorial-text]: ../manual/changes/map-local-tutorial-text.md
[match-statistics-file]: ../manual/changes/match-statistics-file.md
[minimum-weapon-burst]: ../manual/changes/minimum-weapon-burst.md
[mission-difficulty-message]: ../manual/changes/mission-difficulty-message.md
[mission-restart-difficulty]: ../manual/changes/mission-restart-difficulty.md
[mission-start-briefing]: ../manual/changes/mission-start-briefing.md
[more-shape-facings]: ../manual/changes/more-shape-facings.md
[mouse-presence-startup-check]: ../manual/changes/mouse-presence-startup-check.md
[move-to-cell-encoding]: ../manual/changes/move-to-cell-encoding.md
[movie-aspect-fitting]: ../manual/changes/movie-aspect-fitting.md
[multi-engineer-neutral-capture]: ../manual/changes/multi-engineer-neutral-capture.md
[multi-mcv-option]: ../manual/changes/multi-mcv-option.md
[multiplayer-movies]: ../manual/changes/multiplayer-movies.md
[multiplayer-player-structures]: ../manual/changes/multiplayer-player-structures.md
[multiplayer-save-frame-boundary]: ../manual/changes/multiplayer-save-frame-boundary.md
[multiplayer-weapon-overrides-from-rules]: ../manual/changes/multiplayer-weapon-overrides-from-rules.md
[multiple-factory-bonus]: ../manual/changes/multiple-factory-bonus.md
[multiple-instances-option]: ../manual/changes/multiple-instances-option.md
[music-shuffle-default]: ../manual/changes/music-shuffle-default.md
[mutual-refinery-docking]: ../manual/changes/mutual-refinery-docking.md
[observer-seats-and-coach-mode]: ../manual/changes/observer-seats-and-coach-mode.md
[optional-map-and-multiplayer-archives]: ../manual/changes/optional-map-and-multiplayer-archives.md
[optional-score-and-movie-archives]: ../manual/changes/optional-score-and-movie-archives.md
[optional-side-cd-archive]: ../manual/changes/optional-side-cd-archive.md
[out-of-sync-recovery]: ../manual/changes/out-of-sync-recovery.md
[out-of-sync-report]: ../manual/changes/out-of-sync-report.md
[pad-aircraft-whole-list]: ../manual/changes/pad-aircraft-whole-list.md
[partial-burst-target-loss]: ../manual/changes/partial-burst-target-loss.md
[pip-row-length]: ../manual/changes/pip-row-length.md
[place-building-command]: ../manual/changes/place-building-command.md
[player-side-from-country]: ../manual/changes/player-side-from-country.md
[produce-cash-buildings]: ../manual/changes/produce-cash-buildings.md
[production-anim-any-factory]: ../manual/changes/production-anim-any-factory.md
[quickmatch-hides-player-names]: ../manual/changes/quickmatch-hides-player-names.md
[radar-event-ignores-production]: ../manual/changes/radar-event-ignores-production.md
[rally-point-into-shroud]: ../manual/changes/rally-point-into-shroud.md
[rally-point-on-a-plain-click]: ../manual/changes/rally-point-on-a-plain-click.md
[recheck-prerequisites]: ../manual/changes/recheck-prerequisites.md
[refinery-by-trip-cost]: ../manual/changes/refinery-by-trip-cost.md
[repeat-last-production]: ../manual/changes/repeat-last-production.md
[restate-briefing-fallback]: ../manual/changes/restate-briefing-fallback.md
[retire-westwood-online]: ../manual/changes/retire-westwood-online.md
[reveal-crate-idempotent]: ../manual/changes/reveal-crate-idempotent.md
[role-lists-per-country]: ../manual/changes/role-lists-per-country.md
[save-confirmation-message]: ../manual/changes/save-confirmation-message.md
[saved-games-folder]: ../manual/changes/saved-games-folder.md
[scenario-object-owner-resolution]: ../manual/changes/scenario-object-owner-resolution.md
[scenario-theme-rotation]: ../manual/changes/scenario-theme-rotation.md
[scrap-debris]: ../manual/changes/scrap-debris.md
[screenshots-folder]: ../manual/changes/screenshots-folder.md
[selection-filter-commands]: ../manual/changes/selection-filter-commands.md
[self-healing-settings]: ../manual/changes/self-healing-settings.md
[shared-control]: ../manual/changes/shared-control.md
[short-game-fire-sale-keeps-a-structure]: ../manual/changes/short-game-fire-sale-keeps-a-structure.md
[side-base-building]: ../manual/changes/side-base-building.md
[side-factory-prerequisite-planning]: ../manual/changes/side-factory-prerequisite-planning.md
[side-roster-before-a-game]: ../manual/changes/side-roster-before-a-game.md
[sidebar-cameo-ordering]: ../manual/changes/sidebar-cameo-ordering.md
[sidebar-gated-by-yard-country]: ../manual/changes/sidebar-gated-by-yard-country.md
[sidebar-slot-ceiling]: ../manual/changes/sidebar-slot-ceiling.md
[sidebar-strip-capacity]: ../manual/changes/sidebar-strip-capacity.md
[sides-declared-in-side-list]: ../manual/changes/sides-declared-in-side-list.md
[simulate-while-unfocused]: ../manual/changes/simulate-while-unfocused.md
[skirmish-ends-past-passive-houses]: ../manual/changes/skirmish-ends-past-passive-houses.md
[solo-pacing-matches-network]: ../manual/changes/solo-pacing-matches-network.md
[sonic-wave-edge-coverage]: ../manual/changes/sonic-wave-edge-coverage.md
[sonic-wave-edge-sampling]: ../manual/changes/sonic-wave-edge-sampling.md
[soylent]: ../manual/changes/soylent.md
[spawn-house-alliances]: ../manual/changes/spawn-house-alliances.md
[spawn-house-base-nodes]: ../manual/changes/spawn-house-base-nodes.md
[spawn-houses]: ../manual/changes/spawn-houses.md
[spy-marks-its-own-house]: ../manual/changes/spy-marks-its-own-house.md
[stacking-crate-upgrades]: ../manual/changes/stacking-crate-upgrades.md
[stop-holds-position]: ../manual/changes/stop-holds-position.md
[superweapon-teardown-player-guard]: ../manual/changes/superweapon-teardown-player-guard.md
[team-double-tap-centre]: ../manual/changes/team-double-tap-centre.md
[theaters-declared-in-rules]: ../manual/changes/theaters-declared-in-rules.md
[tiberium-infantry-damage]: ../manual/changes/tiberium-infantry-damage.md
[tiberium-infantry-passability]: ../manual/changes/tiberium-infantry-passability.md
[tiberium-overlay-frame-validation]: ../manual/changes/tiberium-overlay-frame-validation.md
[tiberium-overlay-variety-bounds]: ../manual/changes/tiberium-overlay-variety-bounds.md
[tileset-lookup-capacity]: ../manual/changes/tileset-lookup-capacity.md
[totable]: ../manual/changes/totable.md
[trainable-veterancy-crates]: ../manual/changes/trainable-veterancy-crates.md
[type-overrides-from-rules]: ../manual/changes/type-overrides-from-rules.md
[typed-chat-recipients]: ../manual/changes/typed-chat-recipients.md
[unloading-class]: ../manual/changes/unloading-class.md
[vehicle-transports]: ../manual/changes/vehicle-transports.md
[vinifera-tiberium-power]: ../manual/changes/vinifera-tiberium-power.md
[voxel-debris-damage-isolation]: ../manual/changes/voxel-debris-damage-isolation.md
[voxel-debris-null-warhead]: ../manual/changes/voxel-debris-null-warhead.md
[waypoint-delete-from-end]: ../manual/changes/waypoint-delete-from-end.md
[waypoint-loop-plain-click]: ../manual/changes/waypoint-loop-plain-click.md
[weapons-registration-list]: ../manual/changes/weapons-registration-list.md
[zero-power-tiberium-chain-reactions]: ../manual/changes/zero-power-tiberium-chain-reactions.md
