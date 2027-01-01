---
title: Walls and gates
summary: "How to make walls, gates and laser fences, how they connect to each other, and what damages or destroys them."
category: buildings-economy
keys:
  - Wall
  - ToOverlay
  - GuardRange
  - WallOwner
  - Strength
  - DamageLevels
  - Land
  - High
  - Crushable
  - CrushSound
  - Wood
  - Unsellable
  - Gate
  - GateStages
  - GateCloseDelay
  - DeployTime
  - GateUp
  - GateDown
  - GateUpSound
  - GateDownSound
  - GDIGateOne
  - GDIGateTwo
  - NodGateOne
  - NodGateTwo
  - WallTower
  - LaserFencePost
  - LaserFence
related:
  - type: system
    id: production
  - type: system
    id: target-selection
  - type: system
    id: ai-base-building
  - type: system
    id: base-adjacency
---

A wall is an overlay, so it has no health bar and Repair Mode doesn't work on it. Gates, laser fences, and towers such as the Component Tower are buildings.

## Walls

The player builds a wall as a building, which turns into an overlay when it is placed:

```ini title="rules.ini"
[SOMEWALL]              ; BuildingType
Wall=no                 ; boolean, yes turns it into its ToOverlay

[SOMEWALLOVERLAY]       ; OverlayType
Wall=no                 ; boolean, yes for connections, damage and selling
```

```ini title="art.ini"
[SOMEIMAGE]             ; the Image of the building
ToOverlay=              ; OverlayType, required
```

Once the wall is placed, the only building setting that still matters is [`Unsellable`](/keys/unsellable/). Everything else depends on the overlay. A new wall needs [`High=yes`](/keys/high/#scope-overlaytype) to stop low projectiles. With [`Crushable=yes`](/keys/crushable/#scope-aircrafttype), vehicles with [`Crusher=yes`](/keys/crusher/) can crush it.

The building and the overlay can have the same ID, such as `GAWALL`.

### New walls

A new wall needs the same settings as the original concrete wall:

```ini title="rules.ini"
[BuildingTypes]
17=GAWALL

[OverlayTypes]
3=GAWALL

[GAWALL]                ; the rest as for any building
Wall=yes
High=yes                ; stops low projectiles
Strength=150            ; a hit with this damage always counts
GuardRange=5            ; fills gaps to sections up to 5 cells away
```

```ini title="art.ini"
[GAWALL]
ToOverlay=GAWALL
DamageLevels=3          ; hits until it is destroyed
Cameo=WALLICON
NewTheater=yes          ; GAWALL.SHP for snow, GTWALL.SHP for temperate
```

New overlays belong at the end of `[OverlayTypes]`, because maps [store overlays by their position](/formats/rules-registries/) in this list. The game also recognizes the original walls by their position. Maps can only contain the first 255 overlays.

### Filling gaps

When a player places a wall in line with another section of the same wall, the game fills the gap between them for free:

```ini title="rules.ini"
[SOMEWALL]              ; BuildingType with Wall=yes
GuardRange=0            ; float, cells, how far away it can be, 0 is off
```

The distance is rounded down to whole cells. With `5`, the other section can be up to 5 cells away, so up to 4 sections are filled in. This works to the north, east, south and west at the same time, and the cursor shows the new sections before the wall is placed.

Both sections have to belong to the player. If something is in the way, that gap normally isn't filled. The AI doesn't fill gaps.

### Replacing and selling

To repair a damaged section, a player can place the same wall on it again, at the full cost. This only works for the 1st, 3rd and 27th overlays in `[OverlayTypes]` (`GASAND`, `GAWALL` and `NAWALL`). Damaged sections of other walls have to be sold first.

Players can sell their wall sections, but there is no refund. Walls that no building has as its [`ToOverlay`](/keys/tooverlay/) can't be sold. With [`Unsellable=yes`](/keys/unsellable/) on the building of a wall, its sections can't be sold or replaced either.

### Wall damage

A wall section loses one damage level at a time, until it is destroyed:

```ini title="rules.ini"
[SOMEWALLOVERLAY]       ; OverlayType
Wall=no                 ; boolean, yes: can be damaged like a wall
Strength=1              ; integer, damage that always takes a level
```

```ini title="art.ini"
[SOMEIMAGE]             ; the Image of the overlay
DamageLevels=1          ; integer, 1 to 15, hits until it is destroyed
```

If a hit does less damage than `Strength`, the wall section may lose no damage levels. A section without any connection has one level less, but at least one.

The [warhead](/systems/warheads/) needs `Wall=yes`, or `Wood=yes` if the overlay has `Armor=wood`. `Verses` and other armor types have no effect. Only the section at the center of the explosion is hit, or normally all sections in the radius if the warhead has a [`CellSpread`](/systems/warheads/#explosion-radius).

[Sonic weapons](/keys/issonic/) hit every wall in their path with the [`AmbientDamage`](/keys/ambientdamage/) of the `Primary` weapon, regardless of the warhead.

### Wall artwork

The SHP file of the overlay has 16 frames for each of the [`DamageLevels`](/keys/damagelevels/), starting with the undamaged wall. After them come the same number of shadow frames in the same order.

The 16 frames show the wall with different connections. Add up the numbers of the sides on which it connects to get the frame:

| Side | Number |
| --- | --- |
| North, up and to the right on the screen | 1 |
| East, down and to the right | 2 |
| South, down and to the left | 4 |
| West, up and to the left | 8 |

Frame `0` is a section without connections, and frame `5` is part of a wall from north to south. After the wall sections lose one damage level, their frames are `16` and `21`.

Remap colors in the artwork always show the local player's color, regardless of who owns the wall.

### Walls on the map

Walls that are already on the map belong to the owner of the closest building when the game starts:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
WallOwner=yes           ; boolean, no ignores this building

[SOMECOUNTRY]           ; HouseType
WallOwner=yes           ; boolean, no ignores all of its buildings
```

Only buildings that are placed on the map count, regardless of their distance. If there are none, the walls belong to nobody. This is common in skirmish and multiplayer, because the bases and units that players start with are added later.

The owner doesn't change afterward, even if the building is captured or destroyed. Only the owner can sell the wall, fill gaps to it, or place gates and towers on it.

## Wall connections

A wall section connects to sections of the same wall next to it, regardless of who owns them. Different walls never connect to each other. The original walls also connect to a tower and to [gates](/systems/walls-and-gates/#gates):

```ini title="rules.ini"
[General]
WallTower=              ; BuildingType, foundation 1x1
GDIGateOne=             ; BuildingType, foundation 3x1
GDIGateTwo=             ; BuildingType, foundation 1x3
NodGateOne=             ; BuildingType, foundation 3x1
NodGateTwo=             ; BuildingType, foundation 1x3
```

| Setting | Connects to | On which sides |
| --- | --- | --- |
| `WallTower` | 1st and 3rd overlays (`GASAND`, `GAWALL`) | All four |
| `GDIGateOne` | 1st and 3rd overlays | East and west |
| `GDIGateTwo` | 1st and 3rd overlays | North and south |
| `NodGateOne` | 27th overlay (`NAWALL`) | East and west |
| `NodGateTwo` | 27th overlay | North and south |

The game recognizes these walls by their position in `[OverlayTypes]`, not by their name. A new wall only connects to itself, unless it replaces one of them in the list. Each setting takes a single building, so a new gate that should connect to walls has to replace the original one.

Players can place these buildings on their own sections of the same walls. The sections are removed without a refund. If the wall [can't be sold](/systems/walls-and-gates/#replacing-and-selling), its sections aren't removed and can block the open gate.

## Gates

A gate is a building that opens for ground units of its owner and allies, and closes behind them:

```ini title="rules.ini"
[SOMEGATE]              ; BuildingType
Gate=no                 ; boolean
DeployTime=0            ; float, minutes at 15 fps, to open, and again to close
GateCloseDelay=0        ; float, minutes at 15 fps, until it closes again
```

To let players place the gate on their own walls and make walls connect to it, also set it as one of the [gates in `[General]`](/systems/walls-and-gates/#wall-connections).

Units normally wait until the gate is fully open. It closes `GateCloseDelay` minutes after it starts to open. While a unit is in the gate, the timer restarts. Once the gate is closing, a unit in the gate doesn't stop it, but it opens again if another unit of its owner or an ally wants to pass.

If there is no way around a closed gate, enemy units attack it with any weapon that can hit it. While the gate is open, they can pass too.

Gates also work during [low power](/systems/power/) and while they are disabled by an [EMP](/systems/emp-pulse/).

### Gate artwork

A gate needs an SHP with frames for its movement, once undamaged and once damaged:

```ini title="art.ini"
[SOMEIMAGE]             ; the Image of the building
GateStages=9            ; integer, 2 or more, number of frames to open
Buildup=                ; filename, without extension, can be the same SHP
```

| Frames | What they show |
| --- | --- |
| `0` to `GateStages` - 1 | The gate from closed to fully open |
| `GateStages` | The start of the buildup, if `Buildup` is the same SHP |
| `GateStages` + 1 to 2 × `GateStages` | The same as the first row, but damaged, at [yellow health](/keys/conditionyellow/) or below |

The shadows of all these frames follow in the same order, in the second half of the file. If you add unused frames, add the same number to both halves.

When the gate closes, its frames play backward. The buildup also plays backward, from frame `GateStages` to `0`. A gate without a [`Buildup`](/keys/buildup/) can't be sold.

### Gate sounds

The names of the sounds are about gates that sink into the ground, so "down" is for opening and "up" for closing:

```ini title="rules.ini"
[SOMEGATE]              ; BuildingType with Gate=yes
GateDownSound=          ; VocType, starts to open, default is GateDown
GateUpSound=            ; VocType, starts to close, default is GateUp

[AudioVisual]
GateDown=               ; VocType, for gates without a GateDownSound
GateUp=                 ; VocType, for gates without a GateUpSound
```

## Laser fences

A laser fence blocks ground units, and kills those in its cells when it is switched on. The player only builds the posts, and the game adds the fence between them for free:

```ini title="rules.ini"
[SOMEPOST]              ; BuildingType, foundation 1x1
LaserFencePost=no       ; boolean
GuardRange=0            ; float, cells, 2 or more, the same for all posts
Strength=0              ; integer, health, set it above 0

[SOMEFENCE]             ; BuildingType, one section, foundation 1x1
LaserFence=no           ; boolean, only the first BuildingType with yes counts
Strength=0              ; integer, set it above 0
```

A new post connects to the next post of the same player to the north, east, south and west, if it is at most [`GuardRange`](/keys/guardrange/) cells away.

There is no fence in a direction if another building or fence is in between, or if a section can't be placed in one of the cells. This is the case on walls and most other overlays, trees, slopes, bridges, even destroyed ones, and land without [`Buildable=yes`](/keys/buildable/). Units, Tiberium and veins don't prevent a fence, and it removes the Tiberium in its cells.

On a map, only place the posts. The game adds the fences when the map starts.

### Fence power

A fence is on while the posts at both ends are finished and working. It goes off if one of them is being sold, is [switched off](/systems/power/#switching-buildings-off) or is disabled by an [EMP](/systems/emp-pulse/). [Low power](/systems/power/) has the same effect if the post has [`Powered=yes`](/keys/powered/) and a negative [`Power`](/keys/power/#scope-buildingtype), unless it also has [`TogglePower=no`](/keys/togglepower/).

A fence that is off remains on the map, and all units can pass.

### Units in a fence

When a fence is switched on, it kills all units in its cells, even if they are immune to damage or belong to its owner or an ally. The same happens to units that get into a cell while it is on. Aircraft can fly over it.

It also stops low projectiles that aren't homing, except projectiles of its owner and allies.

To spare units of the owner and allies, you would have to set [`AffectsAllies=no`](/keys/affectsallies/) on the [`C4Warhead`](/keys/c4warhead/), which changes C4 as well.

### Removing fences

Weapons can't damage a fence, only its posts. When a post is destroyed, sold or captured, its fences disappear. A captured post then connects to the posts of its new owner.

Players can place two types of buildings on their own fences:

- Another post replaces the section in its cell and connects to both sides.
- A [gate](/systems/walls-and-gates/#gates) removes the whole fence between the two posts.

### Fence artwork

The building with `LaserFence=yes` needs an SHP with these frames:

| Section | East-west fence | North-south fence |
| --- | --- | --- |
| Middle | `0` | `4` |
| West or south end | `1` | `5` |
| East or north end | `2` | `6` |
| Only one section between the posts | `3` | `7` |
| Fence is off | `8` | `12` |

North on the map is up and to the right on the screen. Frames `16` to `31` are the shadows in the same order. The other frames up to `15` aren't used, but leave them in the file so that the shadows are in the right place.
