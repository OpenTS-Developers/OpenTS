---
title: Triggers
summary: "How to make something happen in a mission: which events set off a trigger, how often it fires, and how triggers work together."
category: maps-scenarios
keys:
  - CellTagsIgnoreStealth
  - Civilian
  - ComesNearWaypointDistance
  - DropZoneAnim
  - DropZoneRadius
  - RevealTriggerRadius
  - TalkBubbleTime
  - ZoomInFactor
related:
  - type: format
    id: scenario-triggers
  - type: format
    id: tutorial-ini
  - type: system
    id: mission-settings
  - type: system
    id: campaign-progression
  - type: system
    id: ai-team-production
  - type: system
    id: crates
  - type: system
    id: lighting
  - type: event
    id: TEVENT_ANY
  - type: action
    id: TACTION_ALLOWWIN
  - type: action
    id: TACTION_FORCE_TRIGGER
---

A trigger waits for one or more [events](/mapping/events/). When all of them are true, it fires: its [actions](/mapping/actions/) are executed in the order in which they are written. Every trigger also needs a tag, which connects it to the map and determines how often it can fire.

This trigger shows a message the first time a GDI vehicle or infantry unit enters a certain cell:

```ini title="map file"
[Triggers]
AMBUSH=GDI,<none>,Ambush,0,1,1,1,0 ; example trigger, belongs to GDI

[Events]
AMBUSH=1,1,0,0          ; Entered by, house 0 is GDI

[Actions]
AMBUSH=1,11,0,1,0,0,0,0,A ; Text Trigger, text 1

[Tags]
AMBUSHTAG=0,Ambush,AMBUSH ; the 0 in front: volatile, fires once

[CellTags]
75060=AMBUSHTAG         ; the cell with X 60 and Y 75

[Basic]
NewINIFormat=4          ; map editors set this

[Tutorial]
1=It's an ambush!
```

The easiest way to make triggers is to use a map editor such as the [World-Altering Editor](https://github.com/CnCNet/WorldAlteringEditor). [Triggers in maps](/formats/scenario-triggers/) lists every field, if you want to write or check these lines yourself.

## Tags

A trigger without a tag never fires. Where to put the tag depends on the events of the trigger:

| What the event is about | Where the tag goes | Examples |
| --- | --- | --- |
| A unit or building | On this unit or building, in its [line in the map](/formats/scenario-objects/) | [Destroyed by anything](/mapping/events/tevent-destroyed-any/), [Attacked by any house](/mapping/events/tevent-attacked/), [Selected by player](/mapping/events/tevent-selected/) |
| A place on the map | On a cell, in `[CellTags]` | [Entered by...](/mapping/events/tevent-player-entered/), [Bridge destroyed](/mapping/events/tevent-bridge-destroyed/) |
| Something else | Nowhere. Its line in `[Tags]` is enough | [Elapsed Time...](/mapping/events/tevent-time/), [Credits exceed...](/mapping/events/tevent-credits/), [Local is set...](/mapping/events/tevent-local-set/) |

You can put the same tag on several units, buildings or cells. They then share one trigger. But each unit, building and cell can only have one tag, so [link triggers](/systems/trigger-springing/#linked-triggers) if it has to react to different things.

A team gets a tag with [`Tag`](/keys/tag/) in its TeamType. Every team has its own copy of the trigger, so even one that fires once can fire once for each team. Only use events for units there, such as Destroyed by anything.

A tag can also move with infantry. If a trigger is [transferable](/formats/scenario-triggers/#triggers), an engineer with its tag passes it on to the building that the engineer captures.

### Trigger owner

Each trigger belongs to a house. Some events check this house, such as [Credits exceed...](/mapping/events/tevent-credits/) and [Building exists...](/mapping/events/tevent-building-exists/), and some actions affect it, such as [Make ally...](/mapping/actions/taction-make-ally/). Many others have a house of their own: reinforcements belong to the [`House`](/keys/house/) of their TeamType.

If the owner isn't in the game, such as a country that nobody plays in multiplayer, the trigger doesn't exist. In multiplayer maps, use [`Spawn1` to `Spawn8`](/formats/scenario-objects/#spawn-houses) for the players at the starting positions.

## Persistence

The persistence of a tag determines how often its trigger can fire. It is the number at the start of the tag's line:

| Number | Persistence | In the World-Altering Editor | When the trigger fires |
| --- | --- | --- | --- |
| `0` | volatile | one-time, single-object condition | Once, when its events happen to any of the units, buildings or cells with the tag |
| `1` | semi-persistent | one-time, multi-object condition | Once, when its events have happened to all of the units, buildings or cells with the tag |
| `2` | persistent | repeating, single-object condition | [Again and again](/systems/trigger-springing/#repeating-triggers) |

Most triggers need a volatile tag.

### All of several targets

A semi-persistent tag is for goals such as "destroy all of these buildings": put it on each of them. Use the event [Destroyed by anything](/mapping/events/tevent-destroyed-any/), which also happens when a building is sold or captured. With [Destroyed by any house](/mapping/events/tevent-destroyed/), the trigger never fires if the owner sells one of the buildings.

For [Entered by...](/mapping/events/tevent-player-entered/), a semi-persistent tag works on cells: the trigger fires when each of them has been entered. It doesn't work with several buildings or vehicles that infantry has to enter.

Don't use a semi-persistent tag for events such as time, credits or variables. Without a unit, building or cell that has the tag, the trigger never fires.

### Repeating triggers

Only a few events work well with a persistent tag:

- [Entered by...](/mapping/events/tevent-player-entered/), [Attacked by any house](/mapping/events/tevent-attacked/), [Attacked by (house)...](/mapping/events/tevent-attacked-by/), [Paralyzed](/mapping/events/tevent-paralyzed/) and [Enemy In Spotlight... (repeating)](/mapping/events/tevent-enemy-in-spotlight-repeating/) make the trigger fire each time they happen.
- [Elapsed Time...](/mapping/events/tevent-time/) and [Random delay...](/mapping/events/tevent-random-time/) make it fire again and again after this time.

If something is true for a while, such as Credits exceed, the trigger fires in every frame until it is no longer true. Add Elapsed Time to the same trigger so that it waits after each time it fires.

Other events, such as Selected by player or [Pickup Crate (any)](/mapping/events/tevent-pickup-crate-any/), stay true after they happen for the first time. The trigger can then fire again although nothing new has happened, and with Pickup Crate (any) it fires in every frame. Use a volatile tag for them, or let the trigger remove itself with [Destroy Trigger](/mapping/actions/taction-destroy-trigger/).

## Trigger events

If a trigger has several events, it only fires when all of them are true together. There is no "or": make a trigger with the same actions for each event instead.

Not every combination works, because many events only last for a moment:

| Event | In a trigger with several events |
| --- | --- |
| Something that stays true for a while: credits, power, variables, time, which buildings exist | Has to be true when the trigger fires |
| [Zone Entry by...](/mapping/events/tevent-enters-zone/), [Crosses Horizontal Line...](/mapping/events/tevent-cross-horizontal/), [Crosses Vertical Line...](/mapping/events/tevent-cross-vertical/), [Leaves map (team)...](/mapping/events/tevent-leaves-map/), [Build Building Type...](/mapping/events/tevent-build/) and the same for units, infantry and aircraft | Counts from then on. The other events can come later |
| Entered by, Attacked by any house, Attacked by (house), Paralyzed, Enemy In Spotlight (repeating) | Has to happen while all the other events are true |
| Any other, such as Destroyed by anything, Selected by player or Comes near waypoint | With a persistent tag, counts from then on. With other tags, normally has to happen while the others are true |

So "somebody enters the cell while local variable `5` is set" works in one trigger, but "somebody enters the cell and the building is attacked" doesn't. For such combinations, make a separate trigger for each event and have each trigger set a different [local variable](/systems/trigger-springing/#variables). A third trigger then waits for both variables.

[Spied upon](/mapping/events/tevent-spied/), [Thieved by...](/mapping/events/tevent-thieved/) and [Civilians Evacuated](/mapping/events/tevent-evac-civilian/) never happen. To notice a spy or thief, use Entered by with a tag on the building or vehicle.

### Cell tags

A cell tag reacts to vehicles and infantry that get to its cell, but not to aircraft:

```ini title="rules.ini"
[General]
CellTagsIgnoreStealth=yes ; boolean, no: cloaked units set off cell tags too
```

This applies to the events Entered by, Crosses Horizontal Line, Crosses Vertical Line and Zone Entry. If the cell is under a bridge, Entered by only reacts to units on the bridge.

To notice units on their way, put the same tag on a row of cells that they have to cross. The events for lines and zones need only one cell with the tag.

### Distance to waypoints

The event [Comes near waypoint](/mapping/events/tevent-near-waypoint/) happens when a certain vehicle or infantry unit gets close enough to a waypoint:

```ini title="rules.ini"
[General]
ComesNearWaypointDistance=1280 ; integer, leptons, 256 are one cell
```

The unit needs the tag, not the waypoint. The distance is the same for all triggers. If you need another one in a single place, use a cell tag.

A unit that is already there at the start only counts when it moves.

### Time

[Elapsed Time...](/mapping/events/tevent-time/) and [Random delay...](/mapping/events/tevent-random-time/) are in seconds at 15 fps. The time starts with the mission. For a trigger that is disabled at the start, it begins when [Enable Trigger](/mapping/actions/taction-enable-trigger/) turns it on.

A trigger has only one timer. If it has several of these events, only the first one in its line is used.

The timer starts again when a variable changes that the same trigger waits for. So with Local is set and an Elapsed Time of `10`, the trigger fires 10 seconds after the variable was set.

### Variables

Variables are switches that one trigger sets and another one waits for. Each is either set or clear. There are 50 local and 50 global ones, with the numbers `0` to `49`:

- Local variables only exist in this mission. They are clear at the start, unless you [set a start value](/formats/scenario-triggers/#variables).
- Global variables are passed on to the next mission of the [campaign](/systems/campaign-progression/). Don't use `0` and `1` for anything else: `0` can change where the view starts in the next mission, and `1` which mission it is.

The actions [Local Set...](/mapping/actions/taction-set-local/), [Local Clear...](/mapping/actions/taction-clear-local/), [Global Set...](/mapping/actions/taction-set-global/) and [Global Clear...](/mapping/actions/taction-clear-global/) change them. The [script](/mapping/missions/) of a team can do this too, for example when the team arrives somewhere.

## Linked triggers

A trigger can have a linked trigger in its second field. Both then use the same tag, so a single unit, building or cell can react to different events. This building shows one message when it is attacked and another one when it is destroyed:

```ini title="map file"
[Triggers]
HQHIT=GDI,HQLOST,HQ attacked,0,1,1,1,0 ; example triggers
HQLOST=GDI,<none>,HQ lost,0,1,1,1,0

[Events]
HQHIT=1,6,0,0           ; Attacked by any house
HQLOST=1,48,0,0         ; Destroyed by anything

[Actions]
HQHIT=2,11,0,1,0,0,0,0,A,12,2,HQHIT,0,0,0,0,A ; text 1, Destroy Trigger
HQLOST=2,11,0,2,0,0,0,0,A,12,2,HQLOST,0,0,0,0,A ; text 2, Destroy Trigger

[Tags]
HQTAG=2,HQ,HQHIT        ; persistent, goes on the building
```

- Each trigger waits for its own events. The second one doesn't wait until the first one has fired.
- With a volatile or semi-persistent tag, the first trigger that fires normally removes the others too. That is why this example uses a persistent tag, and each trigger removes itself with Destroy Trigger, so that it fires only once.
- Don't give the linked trigger a tag of its own, or it can fire twice.

## Trigger actions

Most actions do something on the map, such as [Reinforcement (team)](/mapping/actions/taction-reinforcements/), [Text Trigger](/mapping/actions/taction-text-trigger/) or [Play Movie](/mapping/actions/taction-play-movie/). These control other triggers:

| Action | What happens |
| --- | --- |
| [Enable Trigger](/mapping/actions/taction-enable-trigger/) | Turns on a disabled trigger. Its time events start from the beginning |
| [Disable Trigger](/mapping/actions/taction-disable-trigger/) | Turns a trigger off until it is enabled again |
| [Destroy Trigger](/mapping/actions/taction-destroy-trigger/) | Removes a trigger |
| [Destroy Tag](/mapping/actions/taction-destroy-tag/) | Removes a tag with all its triggers |
| [Force Trigger](/mapping/actions/taction-force-trigger/) | Executes the actions of a trigger immediately, whether or not its events have happened. The trigger has to be enabled, and can still fire by itself later |

A trigger that has been removed doesn't come back. But a team that is created later still gets a new copy, if the tag is the [`Tag`](/keys/tag/) of its TeamType.

To have events happen in order, disable the later triggers at the start, and let each trigger enable the next one. What happens while a trigger is disabled normally doesn't count for it.

For a trigger that should only fire through Force Trigger, use the events [-No Event-](/mapping/events/tevent-none/) and Elapsed Time with `0`. The first one keeps it from firing by itself, and the second one makes it work without a tag on a unit or cell. It still needs its line in `[Tags]`:

```ini title="map file"
[Events]
FORCED=2,0,0,0,13,0,0   ; example trigger
```

### Difficulty

You can turn each trigger off separately for easy, normal and hard, for example to bring in a larger team on hard. A trigger that is off at the current difficulty can't be enabled or forced.

In missions, this is the difficulty that the player has chosen. In skirmish and multiplayer, it is the difficulty of the AI from the menu.

### Map reveal

The action [Reveal around waypoint...](/mapping/actions/taction-reveal-some/) removes the shroud around a waypoint for all human players:

```ini title="rules.ini"
[General]
RevealTriggerRadius=5   ; integer, cells, if the action has no radius
```

The action can set its own radius, in the field after the waypoint. This line reveals the map around waypoint `4` with a radius of 8 cells:

```ini title="map file"
[Actions]
VILLAGE=1,17,0,4,8,0,0,0,A ; example trigger
```

### Talk bubbles

A talk bubble above a unit shows who is speaking:

```ini title="rules.ini"
[General]
TalkBubbleTime=5        ; float, seconds of real time
```

Bubbles come from the action [Talk Bubble...](/mapping/actions/taction-talk-bubble/) or from the [team mission](/mapping/missions/tmission-talk-bubble/) with the same name. You can choose between [three pictures](/reference/enums/talk-bubble/) or add your own. Only one bubble is visible on the whole map at a time, so a new one replaces it. The map around the unit is revealed for all human players.

### Zoom

The action [Zoom in](/mapping/actions/taction-zoom-in/) enlarges the middle of the view until [Zoom out](/mapping/actions/taction-zoom-out/):

```ini title="rules.ini"
[General]
ZoomInFactor=2          ; float, 1 or higher, 2: twice as large
```

Always use Zoom out afterward. Until then, the player normally can't click on the map.

## Winning and losing

A mission only ends when a trigger or the script of a team ends it. Even a player who has lost everything doesn't lose automatically. Most missions use two triggers for this, one for winning and one for losing:

```ini title="map file"
[Triggers]
WIN=GDI,<none>,Win,0,1,1,1,0 ; example triggers, the player is GDI
LOSE=GDI,<none>,Lose,0,1,1,1,0

[Events]
WIN=1,11,0,1            ; Destroyed, All: house 1 is Nod, aircraft don't count
LOSE=1,11,0,0           ; Destroyed, All: house 0 is GDI

[Actions]
WIN=1,1,0,0,0,0,0,0,A   ; Winner is: GDI
LOSE=1,2,0,0,0,0,0,0,A  ; Loser is: GDI

[Tags]
WINTAG=0,Win,WIN
LOSETAG=0,Lose,LOSE
```

In both actions, [Winner is...](/mapping/actions/taction-win/) and [Loser is...](/mapping/actions/taction-lose/), enter the house of the player. With any other house, the results are swapped.

If a house only gets its first units and buildings later in the mission, the trigger that checks this house has to be disabled when the mission starts. Otherwise [Destroyed, All...](/mapping/events/tevent-all-destroyed/) is true immediately.

Some missions have an [Allow Win](/mapping/actions/taction-allowwin/) action, which holds back the victory. Read its page before you use it, or the mission can become impossible to win.

## Drop zone flares

A flare shows the player where something is about to happen, such as the arrival of reinforcements. The action [Drop Zone Flare (waypoint)...](/mapping/actions/taction-dz/) puts it on a waypoint and reveals the map around it for all human players:

```ini title="rules.ini"
[AudioVisual]
DropZoneAnim=           ; AnimType, required for the action
DropZoneRadius=4        ; float, cells, only whole cells count
```

The reinforcements need an action of their own. The flare disappears when its [animation](/systems/animations/) ends or when somebody places a building on it.

This trigger puts a flare on waypoint `10` (`K`) and brings in a team:

```ini title="map file"
[Actions]
HELP=2,8,0,0,0,0,0,0,K,7,1,HELPTEAM,0,0,0,0,A ; example trigger and team
```
