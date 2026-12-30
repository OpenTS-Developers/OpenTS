---
title: Glossary
description: "What the words in the manual mean, such as cell, house, lepton, tag and warhead, and where to read more about them."
---

<div class="ots-terms">

## Bridge

There are two types of [bridges](/systems/terrain/#bridges). A high bridge is four height levels above the ground, and units can pass below it. A low bridge lies directly on the ground or water and consists of overlays.

## Cameo

The picture of a unit, building or superweapon in the [sidebar](/systems/sidebar/#cameos).

## Campaign

A series of [missions](/systems/campaign-progression/) that the player starts from the menu. Each campaign has an entry in the `[Battles]` list, such as in `battle.ini`.

## Cell

One square of the map's grid. On the screen, it looks like a diamond. Weapon ranges and sight are measured in cells. A cell is a place on the map, and a [tile](/glossary/#tile) is the picture of the ground there.

## Color scheme

A named color from the list [`[Colors]`](/formats/rules-registries/#colors) in `rules.ini`. Settings of the type `ColorScheme` need such a name, not an RGB color.

## Country

What players choose before a match, such as `GDI` or `Nod`. The [country](/systems/countries/) determines what they can build, and belongs to a [side](/glossary/#side). All countries are listed under `[Houses]` in `rules.ini`, but a [house](/glossary/#house) is something else.

## Crate

An overlay that infantry and vehicles can pick up. [Crates](/systems/crates/) can give the player something, such as money, or do damage.

## Difficulty

The sections `[Easy]`, `[Normal]` and `[Difficult]` in `rules.ini` make units and buildings stronger or weaker. Their names say how hard the game is for whoever gets the values: if the player chooses Easy in a normal campaign, the AI gets [`[Difficult]`](/systems/difficulty/).

## Firestorm

- The expansion of Tiberian Sun, with files such as `firestrm.ini`.
- The [firestorm defense](/systems/laser-fences/), a superweapon that activates the firestorm walls of its owner.

## Fog of war

Darkens the places that a player has explored but doesn't see at the moment, and hides the units there. The [fog of war](/systems/map-visibility/#fog-of-war) is optional, unlike the [shroud](/glossary/#shroud).

## Foundation

The block of cells that a building stands on, such as `2x3`. The picture of the building can be larger than its [foundation](/systems/base-adjacency/#foundation).

## Frame

- One picture of an SHP file or [animation](/systems/animations/#frames).
- The unit of time in many settings, also called a game frame. How long it takes depends on the [game speed](/systems/game-options/#game-speed).

## Harvester

A vehicle with `Harvester=yes`, which collects [Tiberium](/systems/harvesting/) and unloads it at a refinery. A vein harvester has `Weeder=yes` instead and collects [veins](/systems/veins/#vein-harvesting).

## Height level

One step in the height of the ground. A height level is 104 [leptons](/glossary/#lepton) high. The setting [`Height`](/keys/height/) has other meanings, such as the size of a random map.

## House

Everyone in a game who has their own money, units and buildings:

- In skirmish and multiplayer, each player is a house, including the AI. Several players can choose the same [country](/glossary/#country), but each of them gets a house of their own.
- In a mission, the houses are listed under [`[Houses]`](/systems/mission-settings/#mission-houses) in the map. Each one uses a country from the rules.

In `rules.ini`, the list with the same name contains the countries.

## Image ID

The name of the section in `art.ini` that a unit or building uses. It is normally also the name of its [artwork files](/systems/unit-artwork/#image-files). [`Image`](/keys/image/) sets it, and without this setting, it is normally the ID of the unit or building.

## Ion storm

A storm over the whole map. Its lightning does damage, aircraft in the air crash, and hover units can't move. [Ion storms](/systems/ion-storms/) have nothing to do with the ion cannon, which is a superweapon.

## Land type

What a cell counts as for movement and building, such as `Clear`, `Water` or `Tiberium`. The [land type](/systems/terrain/#land-types) comes from the tile or the overlay in the cell.

## Lepton

A small unit of distance. A cell is 256 leptons wide, and a height level is 104 leptons high.

## Locomotor

How a unit moves, such as by driving, walking, hovering or digging. [`Locomotor`](/systems/locomotors/#choosing-a-locomotor) sets it with a long ID.

## Mission

- One map of a [campaign](/systems/campaign-progression/).
- What a unit or building is doing at the moment, such as `Guard`, `Hunt` or `Harvest`. The page [Mission](/reference/enums/mission/) has the whole list.
- One line of a team's [script](/glossary/#script), such as [Attack](/mapping/missions/tmission-attack/) or [Move to waypoint](/mapping/missions/tmission-move/).

## Movement zone

- The value of [`MovementZone`](/keys/movementzone/), which determines where the pathfinding looks for a way for a unit, such as only on land.
- A connected part of the map for units with the same value. For tanks, an island is a zone of its own.

What a unit can enter also depends on its [`SpeedType`](/systems/movement-and-terrain/#where-a-unit-can-go).

## Overlay

Something that lies in a cell, such as a wall, Tiberium, a crate or a low bridge. A cell can only have one [overlay](/systems/terrain/#overlays). Trees are [terrain objects](/glossary/#terrain-object) instead.

## Playable area

The part of the map that players can see and use. [`LocalSize`](/systems/mission-settings/#map-area) sets it, and `Size` is the whole map.

## Prerequisite

A building that a player needs to build something else. A [prerequisite](/systems/production/#prerequisites) can also be a group, such as `POWER`, and any building from its list is then enough.

## Projectile

What flies from a weapon to its target. It has its own section, which sets [how it flies](/systems/projectile-flight/) and what it can be fired at. The [warhead](/glossary/#warhead) determines what happens when it hits.

## Radar

The small map in the sidebar. A player normally needs a building with [`Radar=yes`](/systems/radar/#radar-map) and enough power for it.

## Resetting key

A setting that normally goes back to its default if a later rules file or a map has its section, but not the setting. Repeat [resetting keys](/formats/ini-syntax/#resetting-keys) there, even if you only want to change something else in the section.

## Script

The list of missions that a [team](/glossary/#team) executes one after the other. [Scripts](/mapping/scripts/) are listed under `[ScriptTypes]`. What a trigger does is called an [action](/mapping/actions/) instead.

## SHP

An image file with one or more frames. [SHP files](/formats/shp/) are used for infantry, most buildings, animations, cameos and some vehicles. The other vehicles use [voxel models](/glossary/#voxel).

## Shroud

The black area that a player hasn't explored yet. The [shroud](/systems/map-visibility/#shroud) can also cover explored places again.

## Side

A group of [countries](/glossary/#country) from the list `[Sides]` in `rules.ini`. The [side](/systems/countries/) determines, for example, how the sidebar looks and which EVA messages the player hears. A country and a side can have the same ID, such as `GDI`.

## Sidebar

The panel in which the player builds. Buildings are in the left column of the [sidebar](/systems/sidebar/), and units and superweapons in the right one.

## Skirmish

A match against the AI, without other human players. It uses the same maps and [game options](/systems/starting-forces/) as multiplayer.

## Spawn house

`Spawn1` to `Spawn8` mean the player at a certain starting position, regardless of the country. Maps for skirmish and multiplayer use [spawn houses](/formats/scenario-objects/#spawn-houses) as the owners of units, buildings and triggers. [`spawn.ini`](/formats/spawn-ini/) is something else: the file with which a client starts a match.

## Superweapon

Something that charges and can then be used by the player, such as the ion cannon. [Superweapons](/systems/superweapons/) are listed under `[SuperWeaponTypes]`, and normally come from a building.

## Tag

Connects a [trigger](/glossary/#trigger) with units, buildings or cells. Every trigger needs a [tag](/systems/trigger-springing/#tags), even if it is about something else, such as time. The tag's [persistence](/systems/trigger-springing/#persistence) determines how often the trigger can fire.

## Task force

The list of units that a [team](/glossary/#team) consists of, and how many of each. In INI files, it is written [`TaskForce`](/mapping/task-forces/).

## Team

- A group of units that executes a [script](/glossary/#script) together. The [AI](/systems/ai-team-production/) creates teams, and so do triggers.
- The [TeamType](/mapping/team-types/) is the section with the settings of the team. It sets the task force and the script, and for teams created by triggers also the owner.

## Terrain object

A tree, a large rock or something similar from the list `[TerrainTypes]`. [Terrain objects](/systems/terrain/#terrain-objects) stand in the way of vehicles. Things that lie flat in a cell are usually [overlays](/glossary/#overlay).

## Theater

Determines what the ground of a map looks like, such as temperate or snow. Each [theater](/systems/theaters/) has its own tiles and palettes, and can have its own artwork for trees and buildings.

## Threat

- How dangerous the enemies in an area are, calculated from [`ThreatPosed`](/keys/threatposed/). Some units and teams make detours around such areas.
- The score with which a unit compares possible targets. It depends on the [target preferences](/systems/target-selection/#target-preferences) of the attacker and other things.

## Tiberium

What harvesters collect for credits. There can be up to four [types of Tiberium](/systems/tiberium/#tiberium-types), which are listed under `[Tiberiums]`. On the map, it consists of overlays.

## Tile

A picture of the ground, which can cover one or more [cells](/glossary/#cell). [Tiles](/systems/theaters/#tile-sets) that belong together form a tile set.

## Trigger

Makes something happen on a map: when its events are true, the [trigger](/systems/trigger-springing/) fires and its actions are executed. It needs a [tag](/glossary/#tag).

## Unit

Infantry, vehicles and aircraft, but not buildings. In INI files, `UnitType` only means vehicles from `[VehicleTypes]`, and `TechnoType` means all units and buildings.

## Veterancy

The ranks veteran and elite, which units, and buildings with `Trainable=yes`, normally get for destroying enemies. A [promotion](/systems/veterancy/) can give them abilities, and at elite rank also another primary weapon.

## Voxel

Usually a 3D model, such as that of a tank or aircraft. A [voxel model](/formats/vxl-hva/) consists of a `.VXL` and a `.HVA` file. Strictly speaking, a voxel is one of the small cubes that the model is made of.

## Warhead

Determines what a weapon does when it hits: how much of its `Damage` each armor type takes, how far the damage goes, and which explosion appears. Several weapons can use the same [warhead](/systems/warheads/).

## Waypoint

- A numbered place on the map, from the section [`[Waypoints]`](/systems/mission-settings/#waypoints). Triggers and teams use it.
- One stop on a route that the player plans during the game, a [waypoint path](/systems/waypoint-paths/).

</div>
