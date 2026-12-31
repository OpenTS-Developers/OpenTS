---
title: Shroud and fog no longer grow back where units of allies are watching
category: feature
release: 0.2.0
targets:
- type: system
  id: map-visibility
  effect: changed
- type: key
  id: AllyReveal
  effect: changed
credit: [ZivDero]
---

The game now has a separate [shroud and fog](/systems/map-visibility/) for each player and house. Before, it only had one for the player at this computer. With [`AllyReveal=yes`](/keys/allyreveal/), everybody sees what the units and buildings of their allies see.

In skirmish and multiplayer, the shroud and the fog no longer grow back over ground that these see:

- vehicles and infantry of an ally, with `AllyReveal=yes`
- vehicles, infantry and buildings of a player whose radar your spy has entered
- a unit with a limpet drone of the player

Before, only buildings of allies prevented this, with `AllyReveal=yes`, and the fog could still grow over a part of what they saw.

When the playable area gets larger, the vehicles, infantry and units with a limpet drone from this list now also reveal the new ground. In missions, all of this works as before.

With `AllyReveal=yes`, players now also see what these see:

- infantry of an ally in the air
- buildings of an ally with [`ToTile`](/systems/base-adjacency/#pavement), and those that an ally has just captured
- units with a limpet drone of an ally

If a spy has entered a radar, the player now also sees what these units and buildings of the radar's owner see: aircraft, infantry in the air, buildings with `ToTile`, and newly captured ones.
