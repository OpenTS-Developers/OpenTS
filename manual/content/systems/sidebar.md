---
title: Sidebar
summary: "How units and buildings get their cameo, name and description, how cameos are sorted, and what clicks, buttons and the power bar do."
category: interface-controls
keys:
  - Cameo
  - CameoSortOrder
  - Description
  - Name
  - Nominal
  - SidebarCameoText
  - SidebarSorting
  - SortCameoAsBaseDefense
related:
  - type: system
    id: production
  - type: system
    id: power
  - type: system
    id: superweapons
  - type: system
    id: map-visibility
  - type: system
    id: chat
---

The sidebar shows a cameo for everything that the player can build. Buildings are in the left column. Units and [superweapons](/systems/superweapons/#cameo-and-eva) are in the right one.

## Cameos

These settings give a unit or building its picture and text in the sidebar:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
Name=                   ; string, up to 48 bytes, default is the ID
Description=            ; string, in the tooltip below the name and cost
```

```ini title="art.ini"
[SOMETECHNO]            ; the Image of the unit or building, default is its ID
Cameo=                  ; filename, without .SHP, up to 24 characters
```

The cameo is an SHP file of 64 × 48 pixels with the palette `CAMEO.PAL`. Only the first frame is used, and color `0` is transparent. Don't draw the name into the picture, because the game [writes it on the cameo](/systems/sidebar/#cameo-text).

Put the file into `PCACHE.MIX` or an `ECACHE` archive. If the sidebar shows `XXICON.SHP` instead, the game hasn't found your cameo: a loose file or one in an `EXPAND` archive [doesn't work](/formats/mix/#caching).

For the cameo to appear, players also have to be [able to build](/systems/production/#new-units-and-buildings) the unit or building.

### Cameo text

The game writes the name of each unit, building and superweapon over the lower part of its cameo. Players can turn this off:

```ini title="sun.ini"
[Options]
SidebarCameoText=yes    ; boolean, writes the names on the cameos
```

A long name is split into several lines at spaces and hyphens. A single word that is too long runs over the right edge of the cameo, so use short words in [`Name`](/keys/name/).

## Cameo order

You can change where a cameo appears in its column:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
CameoSortOrder=0        ; integer, lower comes first, can be negative

[SOMEBUILDING]          ; BuildingType
SortCameoAsBaseDefense= ; boolean, among base defenses, default IsBaseDefense
```

```ini title="sun.ini"
[Options]
SidebarSorting=yes      ; boolean, no: new cameos are added at the end
```

The game compares two cameos in these steps, and the first difference determines the order:

1. In the right column: superweapons, infantry, aircraft, vehicles
2. `CameoSortOrder`, lowest first
3. In the left column: normal buildings, walls, gates, base defenses. Laser fences and firestorm walls are sorted with the walls.
4. The position in the list of the type, such as `[BuildingTypes]`

So a wall with `CameoSortOrder=-1` comes before all buildings with `0`, but no number moves a vehicle in among the infantry.

Don't sort cameos by changing the lists, because [maps use these positions](/formats/rules-registries/#new-types).

`SidebarSorting` is a setting of the player. With `no`, `CameoSortOrder` and `SortCameoAsBaseDefense` have no effect.

## Dark and missing cameos

Players can't order anything from a dark cameo. This is when cameos turn dark or disappear:

| Situation | Cameo |
| --- | --- |
| Another building of the same [production category](/systems/production/#production-categories) is being built, on hold or waiting to be placed | Dark |
| All factories for the unit or building are [switched off](/systems/power/#switching-buildings-off) | Dark, unless this unit or building is being built, on hold or ready |
| A positive [`BuildLimit`](/systems/production/#build-limits) is reached | Dark, unless this unit or building is being built, on hold or ready |
| A negative `BuildLimit` is used up | Disappears |
| The last factory for the unit or building is lost | Disappears |
| A [prerequisite](/systems/production/#prerequisites) is lost | Normally doesn't change, but in multiplayer a new order has no effect. Disappears with [`RecheckPrerequisites=yes`](/keys/recheckprerequisites/) |
| The last building with the superweapon is lost | Normally disappears |

A cameo doesn't turn dark when the player has too little money. The order is accepted, and production waits for more credits.

Each column has space for 225 cameos. If there are more, the ones that became available last are missing.

## Clicks

During production, the cameo shows how far along the order is:

| On the cameo | Meaning |
| --- | --- |
| Clock | It is being built. If the clock stops without "On Hold", the player has run out of money, and production goes on when there is more |
| "On Hold" | The player has stopped production, or all factories for it are switched off |
| "Ready" | The building can be placed, or the unit is waiting because it can't leave the factory |
| Number | How many are ordered, including the one being built. A single unit that is being built has no number |

What a click does depends on what is already ordered in the same [build queue](/systems/production/#build-queue):

| Situation | Left click | Right click |
| --- | --- | --- |
| Nothing is ordered | Starts production | No effect |
| This unit is being built | Queues another one | Puts production on hold |
| Another unit is being built | Queues this one | Removes one of this type from the queue |
| This building is being built | No effect | Puts production on hold |
| This unit or building is on hold | Continues production, if a factory is switched on | Removes one of this type from the queue. If there is none, cancels production |
| This unit is ready | No effect | Removes one of this type from the queue. If there is none, cancels production |
| This building is ready | Lets the player [place it](/systems/base-adjacency/#build-area) | Cancels the building |

When production is canceled, the player gets back what was paid.

While a unit is on hold, those behind it in the queue wait too. EVA says nothing when a unit is queued, so only the number on the cameo changes. If the queue is full, or the unit's [`BuildLimit`](/keys/buildlimit/) doesn't allow another one, the game plays [`ScoldSound`](/keys/scoldsound/).

To stop placing a building without losing it, the player right-clicks on the map. A right click on its cameo cancels it.

## Scrolling

The arrows below a column move only this column: a left click by one row, a right click by a whole page. The mouse wheel moves both columns by one row.

There are also hotkeys for both columns, such as [Sidebar PageDown](/commands/sidebarpagedown/), for the left column, such as [Structure List PageDown](/commands/leftsidebarpagedown/), and for the right one, such as [Unit List PageDown](/commands/rightsidebarpagedown/).

## Buttons

Each of the four buttons above the cameos turns on a mode. From left to right:

| Button | In this mode, clicks | Hotkey |
| --- | --- | --- |
| Repair | [Repair buildings](/systems/repair/#building-repair) | [Repair Mode](/commands/togglerepair/) |
| Sell | [Sell buildings and units](/systems/production/#selling) | [Sell Mode](/commands/togglesell/) |
| Power | [Switch buildings off and on](/systems/power/#switching-buildings-off) | [Power Mode](/commands/togglepower/) |
| Waypoint | Create [waypoint paths](/systems/waypoint-paths/) | [Waypoint Mode](/commands/waypointmode/) |

A second click on the button or a right click on the map ends the mode. The first three buttons and their hotkeys only work if the player has a building. None of the four work while the player is placing a building, and Waypoint also needs a [free path](/systems/waypoint-paths/#creating-a-path).

## Power bar

The colors of the bar show whether the base has enough power:

- **Red:** power that the buildings use
- **Yellow:** the first 100 units of power that are left
- **Green:** all power left over beyond that

During [low power](/systems/power/#low-power), the whole bar is red. It can also be red if almost no power is left over.

The more power the buildings produce and use together, the higher the bar is, up to a limit. Damaged and switched-off buildings count in full. To see the exact numbers, the player can hold the mouse over the bar.

## Credits and timer

The credits at the top count up or down to a new amount in small steps, with the sounds in [`CreditTicks`](/keys/creditticks/). The player can already spend new credits while the display is still counting.

The [mission timer](/mapping/actions/taction-set-timer/) appears to the left of the credits.

## Sidebar artwork

You can replace the graphics of the sidebar. All files have to be in a [cached archive](/formats/mix/#caching). "Yes" in the last column means that each side can have its own version in its [side archive](/formats/mix/#side-archives), such as `SIDEC01.MIX` for the first side:

| File | What it is | Different for each side |
| --- | --- | --- |
| `SIDE1.SHP` | Top of the background, behind the buttons | Yes |
| `SIDE2.SHP` | Background of one row of cameos, repeated for each row | Yes |
| `SIDE3.SHP` | Bottom of the background | Yes |
| `ADDON.SHP` | Background below `SIDE3.SHP`, down to the end of the screen | Yes |
| `TABS.SHP` | Bar at the top of the screen, with the "Options" button, the credits and the timer | Yes |
| `RADAR.SHP` | Frame of the radar and the animation that opens it | Yes |
| `REPAIR.SHP`, `SELL.SHP`, `POWER.SHP`, `WAYP.SHP` | Buttons. Frame `0` is normal, frame `1` active | Yes |
| `R-UP.SHP`, `R-DN.SHP` | Arrows. Frame `0` is normal, frame `1` pressed | Yes |
| `POWERP.SHP` | One step of the power bar, 4 pixels high. Frames `0` to `4` are empty, green, yellow, red and white. The bar flashes white when it changes | Yes |
| `XXICON.SHP` | Cameo for everything without a file | Yes |
| `SIDEBAR.PAL` | Palette of all SHP files in this table except `XXICON.SHP` | Yes |
| `CAMEO.PAL` | Palette of the cameos and `XXICON.SHP` | No |
| `GCLOCK2.SHP` | Clock on a cameo. Frames `1` to `54` are the steps of production | No |
| `RCLOCK2.SHP` | Clock of a [charge-drain superweapon](/systems/superweapons/#charge-drain-superweapons) that is ready or active | No |
| `DARKEN.SHP` | Makes a cameo dark | No |

A file in an `ECACHE` archive or `PCACHE.MIX` is used for all sides, even if a side archive has it too.

The sidebar is always on the right and 168 pixels wide. `SIDE2.SHP` has to be 51 pixels high to fit the cameos. How many rows there are depends on the height of the screen.

## Names on the map

When the mouse is over a unit or building on the map, a tooltip shows its name to the owner, allies and observers. All other players only see "Enemy Soldier", "Enemy Unit" or "Enemy Structure", even for civilians and their buildings. To show them the name too, set `Nominal=yes`:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
Name=                   ; string, default is the ID
Nominal=no              ; boolean, yes: all players see the name
```
