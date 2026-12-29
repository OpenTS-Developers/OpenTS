---
format_id: rules-registries
title: Rules registration lists
summary: How to add units, buildings, weapons and other types to the lists in the rules files, such as [VehicleTypes].
kind: registry
files:
  - RULES.INI
  - LANGRULE.INI
  - FIRESTRM.INI
  - LANGFS.INI
  - MPLAYER.INI
  - MPLAYERFS.INI
registrations:
  - { section: InfantryTypes, id_from: value, entry_section: "<InfantryType ID>" }
  - { section: Houses, id_from: value, entry_section: "<HouseType ID>" }
  - { section: VehicleTypes, id_from: value, entry_section: "<UnitType ID>" }
  - { section: AircraftTypes, id_from: value, entry_section: "<AircraftType ID>" }
  - { section: Sides, id_from: key, value: "Comma-separated HouseType IDs" }
  - { section: ProductionCategories, id_from: value, value: "Production category name" }
  - { section: Theaters, id_from: value, entry_section: "<Theater ID>" }
  - { section: SuperWeaponTypes, id_from: value, entry_section: "<SuperWeaponType ID>" }
  - { section: BuildingTypes, id_from: value, entry_section: "<BuildingType ID>" }
  - { section: TerrainTypes, id_from: value, entry_section: "<TerrainType ID>" }
  - { section: SmudgeTypes, id_from: value, entry_section: "<SmudgeType ID>" }
  - { section: OverlayTypes, id_from: value, entry_section: "<OverlayType ID>" }
  - { section: Animations, id_from: value, entry_section: "<AnimType ID>" }
  - { section: VoxelAnims, id_from: value, entry_section: "<VoxelAnimType ID>" }
  - { section: Weapons, id_from: value, entry_section: "<WeaponType ID>" }
  - { section: ArmorTypes, id_from: value, entry_section: "<ArmorType ID>" }
  - { section: Warheads, id_from: value, entry_section: "<WarheadType ID>" }
  - { section: Particles, id_from: value, entry_section: "<ParticleType ID>" }
  - { section: ParticleSystems, id_from: value, entry_section: "<ParticleSystemType ID>" }
  - { section: Tiberiums, id_from: value, entry_section: "<Tiberium ID>" }
  - { section: Colors, id_from: key, value: "Hue, saturation, value" }
source_files:
  - code/rules.cpp
  - code/armortype.cpp
  - code/tiberium.cpp
  - code/init.cpp
---

"ID from" says where the ID of the type is: after the `=` ("Value") or in front of it ("Key"). "Definition" is the section with its settings, or what else to enter. The sections of animations are in `art.ini`.

## New types

To add a unit, a weapon or another type, enter its ID in the list for its type, and add a section with this name:

```ini title="rules.ini"
[VehicleTypes]
; after the original entries
51=AMMOTRUCK        ; example vehicle

[AMMOTRUCK]
Name=Ammo Truck
; the other settings of the vehicle
```

- An ID can have up to 24 characters.
- The name of the section has to match the entry in the list exactly, including upper and lower case. Otherwise the type only has default settings.
- The label in front of the `=` doesn't have to be a number, but it has to be different for each entry of the list. If two lines of the same list in one file have the same label, only the later one is used, and the other type is missing. The [debug log](/using/debug-logging/) notes this.
- Projectiles have no list. It's enough to enter their ID in [`Projectile`](/keys/projectile/) of a weapon.
- [`[Tiberiums]`](/systems/tiberium/#tiberium-types) can have at most four entries.

**Add new types at the end of a list.** The game numbers the types in the order of the list, starting with `0`. The labels don't change this order. Maps store many types by this number: overlays, and the buildings, vehicles, animations and weapons in trigger events, trigger actions and team missions. If you insert, remove or move an entry, existing maps can get a different type, and the game can crash if a number no longer exists.

If you add a `[Weapons]` list to `rules.ini`, its weapons are numbered before all original ones, so check the weapon in [`Do Explosion At`](/mapping/actions/taction-do-explosion/) actions of existing maps.

## Several files

All rules files and maps can have these lists, except `[Theaters]`. The types of each file are added after those of [the files before it](/formats/multiplayer-rules/#when-they-are-read).

- The labels only have to be different within one file: `1=REAPER` in `firestrm.ini` doesn't replace `1=MCV` from `rules.ini`.
- A type that is already in the list doesn't move if a later file lists it again.
- A later file can't take a type out of the list. Set [`TechLevel=-1`](/keys/techlevel/#scope-aircrafttype) for a unit that nobody should be able to build.
- Countries that are only in `firestrm.ini` or a map [can't be chosen](/formats/multiplayer-rules/#what-they-cannot-do) before a game.
- In a mission, `[Houses]` has to start with all countries of the rules in their original order, even if you add one. Otherwise the mission gets the wrong countries and can crash.

## Unknown names

Most settings create a new type if they contain an unknown name. It only has default settings, so it usually has no picture or does no damage, and there is no error message. This happens when a name is misspelled or belongs to the wrong type, such as a vehicle where the setting needs infantry.

Some settings ignore an unknown name instead, such as `Prerequisite`, `Owner`, `FreeUnit`, and everything that needs a sound, a movie or a color. An unknown armor type becomes `none`. See the table of [types](/formats/ini-syntax/#types-of-values).

Projectiles and the weapons of units don't need an entry in a list. Enter every other type, even if another setting already uses it. Without an entry, some types work and others only have default settings, because the game doesn't read their section. This happens, for example, to a building that is only used in [`DeploysInto`](/keys/deploysinto/) of a vehicle, and to a weapon that is only used in [`AirburstWeapon`](/keys/airburstweapon/).

## Sides

In `[Sides]`, the ID of the side is in front of the `=`, and its countries come after it. This adds a country to the Mutant side:

```ini title="rules.ini"
[Houses]
; after the original entries
4=Forgotten         ; example country

[Sides]
Mutant=Special,Forgotten
```

- Don't write spaces around the commas, or the country isn't added.
- Every country has to be in `[Houses]` of the same file or an earlier one. The debug log notes those that aren't.
- A later file only has to list the new countries of a side. This doesn't change the side of the others.
- A country that isn't listed here can choose its side with [`Side`](/keys/side/#scope-housetype) in its own section.
- Add new sides at the end. The position of a side determines which [archives](/formats/mix/#side-archives) it uses, and [AI triggers](/mapping/ai-triggers/) store it as a number.

A side can also have a section with its ID, for settings such as its [`Crew`](/keys/crew/#scope-side) and [`RegularPowerPlant`](/keys/regularpowerplant/).

## Colors

`[Colors]` contains the colors that settings of the type `ColorScheme` use:

```ini title="rules.ini"
[Colors]
Gold=34,160,255     ; hue, saturation, value
```

The three numbers go from 0 to 255. A later file or a map can add colors, but not change one that already exists.

Don't remove any of the original colors, and add new ones at the end. The game uses some of them by their position or name, such as the [colors of the players](/keys/color/#scope-multiplayer-settings), and can crash without them.

## Armor types

`[ArmorTypes]` adds armor types to `none`, `wood`, `light`, `heavy` and `concrete`:

```ini title="rules.ini"
[ArmorTypes]
0=plate             ; example armor type

[plate]
BaseArmor=heavy

[MMCH]              ; Titan
Armor=plate
```

The [`Verses`](/keys/verses/) of all warheads have one value for each armor type, in the order of the list. New ones come after the five original ones, so in this example, the sixth value of `Verses` is for `plate`. If a warhead has no value for an armor type, [`BaseArmor`](/keys/basearmor/) or [`Modifier`](/keys/modifier/) determines the damage.

The section can also have [`ForceFire`](/keys/forcefire/#scope-armortype), [`PassiveAcquire`](/keys/passiveacquire/#scope-armortype) and [`Retaliate`](/keys/retaliate/#scope-armortype). The five original armor types can have a section with the same settings, and don't need an entry in the list.

A new armor type has to be listed in the same file as the [`Armor`](/keys/armor/#scope-aircrafttype) that uses it, or in an earlier one. Otherwise the unit or building gets `none`.

## Production categories

`[ProductionCategories]` adds [production categories](/systems/production/#production-categories) to `Default`, `Naval` and `Defense`. They are only names and have no section. Units use them in [`ProductionCategory`](/keys/productioncategory/), and factories in [`FactoryCategories`](/keys/factorycategories/):

```ini title="rules.ini"
[ProductionCategories]
0=Hover             ; example category

[HVR]               ; Hover MLRS
ProductionCategory=Hover

[GAWEAP]            ; GDI war factory
FactoryCategories=Default,Hover
```

You can add up to 13 categories, in all rules files and the map together. Their names can't contain a comma or a colon. The settings that use a category have to be in the same file as its entry in the list, or in a later one.

## Theaters

Without a `[Theaters]` list, the game has the theaters `TEMPERATE` and `SNOW`. A list replaces them, so enter them too if you want to keep them:

```ini title="rules.ini"
[Theaters]
0=TEMPERATE
1=SNOW
2=DESERT            ; example theater

[DESERT]
Suffix=DES
; the other settings of the theater
```

`TEMPERATE` and `SNOW` use their original settings and don't need a section. [Theaters](/systems/theaters/#new-theaters) explains what a new one needs.

The game only reads this list from `rules.ini` and `firestrm.ini`, and only when it starts. It uses `firestrm.ini` even when Firestorm isn't enabled.

Saved games store the theater by its position in the list. If the position changes, older saved games open with a different theater or none.
