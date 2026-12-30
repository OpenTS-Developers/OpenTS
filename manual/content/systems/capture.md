---
title: Infantry abilities
summary: "How infantry captures and repairs buildings, blows them up, spies on them, steals vehicles or wears a disguise, and how fear, cyborgs and idle actions work."
category: combat-targeting
keys:
  - Agent
  - AIDetectDisguise
  - BerzerkAllowed
  - BridgeRepairHut
  - C4
  - C4Delay
  - C4Warhead
  - Capturable
  - ConditionRed
  - Crawls
  - Cyborg
  - DetectDisguise
  - Disguise
  - Disguised
  - Doggie
  - Engineer
  - EngineerCaptureLevel
  - Fearless
  - Fraidycat
  - IdleActionFrequency
  - Infiltrate
  - NonVehicle
  - Repairable
  - Thief
  - VehicleThief
related:
  - type: system
    id: repair
  - type: system
    id: veterancy
  - type: system
    id: target-selection
  - type: system
    id: produce-cash
---

With these settings, infantry can do something with a building or vehicle when it gets there. None of them needs a weapon:

| Setting | What the infantry does | Used up |
| --- | --- | --- |
| `Engineer=yes` | [Captures](/systems/capture/#engineers) enemy buildings, repairs its owner's and allied buildings, and repairs [bridges](/systems/capture/#bridge-repair) | Yes |
| `C4=yes` | Blows up buildings with a [charge](/systems/capture/#demolition-charges) | No |
| `Agent=yes` and `Infiltrate=yes` | [Spies](/systems/capture/#spies) on buildings | Yes |
| `VehicleThief=yes` | [Steals](/systems/capture/#vehicle-thieves) vehicles and landed aircraft | Yes, but usually comes out again when the vehicle or grounded aircraft is destroyed |

The trigger event [Entered by...](/mapping/events/tevent-player-entered/) works for all of them, including spies. Attach it to the building or vehicle.

## Engineers

An engineer that enters an enemy or neutral building captures it. In a building of its owner or an ally, it restores full health immediately and for free:

```ini title="rules.ini"
[SOMEINFANTRY]          ; InfantryType
Engineer=no             ; boolean

[SOMEBUILDING]          ; BuildingType
Capturable=no           ; boolean, yes: can be captured
Repairable=yes          ; boolean, no prevents repairs
```

The health of an enemy building doesn't matter, unless [Multi Engineer](/systems/capture/#multi-engineer) is on.

Units inside a captured building change sides with it, and so does an aircraft on its landing pad. If the captured building was the old owner's last factory of its kind, what they were producing in it is canceled, and they get the credits back. The new owner doesn't get a [`FreeUnit`](/keys/freeunit/).

### Cursor

The cursor shows what an engineer can do with a building:

```ini title="rules.ini"
[General]
EngineerCaptureLevel=1  ; float, share of Strength, only changes the cursor
```

These are the cursors of an engineer without a weapon:

| Building | Cursor |
| --- | --- |
| Own or allied, damaged | Repair |
| Own or allied, at full health | Crossed-out repair, the engineer can't enter |
| Enemy, `Capturable=yes` | Enter |
| The same, with its health above `EngineerCaptureLevel` | Normal mouse pointer, but the engineer can still capture it |
| Enemy, `Capturable=no` | Normal mouse pointer, the engineer can't enter |

Engineers can't repair buildings with [`Repairable=no`](/keys/repairable/), or deployed vehicles other than Construction Yards.

### Multi Engineer

With the game option Multi Engineer, an engineer can only capture a building that is at red health or below ([`ConditionRed`](/keys/conditionred/)). If the building has more health, the engineer damages it instead. With the default `ConditionRed`, it normally takes three engineers to capture an undamaged building.

The option is in the skirmish menu and the network lobby, and clients can set `MultiEngineer` in [`spawn.ini`](/formats/spawn-ini/). It has no effect in missions.

Buildings that belong to `Neutral` are always captured by the first engineer.

### Bridge repair

An engineer repairs a destroyed bridge when it enters a bridge repair hut, which is a building with [`BridgeRepairHut=yes`](/keys/bridgerepairhut/) within 2 cells of the bridge.

The hut can belong to anyone, and engineers can't capture it. It needs `Repairable=yes`, the default, or players can't send an engineer there.

### AI engineers

An engineer of the AI looks for buildings by itself on the missions `Hunt` and `Area Guard`, but not on `Guard`. For `Area Guard`, an engineer without a weapon needs a [`GuardRange`](/keys/guardrange/). It then looks for buildings up to twice the `GuardRange` away, but at most 16 cells.

It captures enemy buildings, and repairs its owner's and allied buildings at red health or below. Without a weapon, it only chooses buildings with `Capturable=yes`, even for repairs. It never repairs buildings without a `Cost`.

In skirmish and multiplayer, it normally ignores [neutral buildings](/systems/produce-cash/#ai), and the AI usually [sells](/systems/ai-base-building/#selling-and-rebuilding) the buildings that it captures.

## Demolition charges

Infantry can plant a charge on a building and run away before it explodes:

```ini title="rules.ini"
[SOMEINFANTRY]          ; InfantryType
C4=no                   ; boolean

[SOMEBUILDING]          ; BuildingType
Repairable=yes          ; boolean, no prevents charges

[CombatDamage]
C4Delay=.03             ; float, minutes at 15 fps, until it explodes
C4Warhead=              ; WarheadType, always set one with an AnimList
```

The charge destroys the building regardless of its health and armor, and even with `Immune=yes`, unless it is a [bridge repair hut](/keys/bridgerepairhut/) with `Immune=yes`. It can't be removed: the building also explodes if it is repaired or captured in the meantime. Until then, the building can't be sold or undeployed.

The player gets the demolition cursor over enemy buildings, except those with [`LegalTarget=no`](/keys/legaltarget/) and deployed vehicles with [`Capturable=no`](/keys/capturable/). To blow up their own or allied buildings, they have to force-fire at them.

Armed infantry can also get this ability with a promotion, with `C4` in its [`VeteranAbilities`](/keys/veteranabilities/) or [`EliteAbilities`](/keys/eliteabilities/). For the second one, [`VeteranCap`](/keys/veterancap/) has to be `2` or more.

## Spies

A spy that enters an enemy building lets its player look into it:

```ini title="rules.ini"
[SOMEINFANTRY]          ; InfantryType
Agent=no                ; boolean
Infiltrate=no           ; boolean, yes: enters buildings as a spy

[SOMEBUILDING]          ; BuildingType
Capturable=no           ; boolean, yes: even an unarmed spy can enter it
```

When the player selects the building, they see:

- its pips
- the cameo of what it is producing
- how much power its owner produces and uses, if the building has a positive [`Power`](/keys/power/#scope-buildingtype)

If the building has [`Radar=yes`](/keys/radar/), the player also sees everything that the units and buildings of its owner see.

This lasts until the building is destroyed or the player captures it. Allies of the player don't see any of it. Spying doesn't steal credits, shut down the power or reset superweapons, so it gives the AI nothing.

## Vehicle thieves

A vehicle thief gets into an enemy vehicle or landed aircraft, which then belongs to the thief's player:

```ini title="rules.ini"
[SOMEINFANTRY]          ; InfantryType
VehicleThief=no         ; boolean

[SOMEVEHICLE]           ; UnitType
NonVehicle=no           ; boolean, yes to protect it from thieves
```

Players can't send a thief to a deployed vehicle or a train ([`IsTrain=yes`](/keys/istrain/)). While the game option Harvester Truce is on, they can't steal the vehicles in [`HarvesterUnit`](/keys/harvesterunit/) either.

The vehicle keeps its health and rank. Passengers inside don't change sides, even when the new owner unloads them.

When a stolen vehicle is destroyed, the thief normally gets out again, but not if a [passenger](/systems/transports/#losing-a-transport) does. The thief then belongs to whoever owned the vehicle last. The thief only gets out of a stolen aircraft if it is destroyed on the ground, but not on a landing pad.

A thief of the AI looks for vehicles by itself on `Hunt`. On `Area Guard`, it only does so if it has a [`GuardRange`](/keys/guardrange/) and no weapon. With a weapon, it shoots at vehicles in range instead.

## Disguise

Disguised infantry looks like another infantry type to all other players, including allies:

```ini title="rules.ini"
[SOMEINFANTRY]          ; InfantryType
Disguised=no            ; boolean

[General]
Disguise=               ; InfantryType, what it looks like

[SOMESIDE]              ; a side, such as [GDI]
Disguise=               ; InfantryType, default is the one in [General]
```

They see it in their own color, even on the radar, as if it belonged to them. Only its owner sees what it really is. It doesn't lose the disguise when it moves, fires or is hit.

Units and buildings don't attack disguised infantry automatically. But players can order an attack on it, units that it attacks can retaliate, and explosions damage it.

The infantry in `Disguise` only replaces the artwork. The disguised infantry still uses its own [`Sequence`](/keys/sequence/), so both infantry types need the same order of frames in their SHP files, or the disguise shows the wrong ones.

### Seeing through a disguise

Units and buildings normally ignore disguised infantry until a player orders an attack or it attacks them. These settings let them attack it automatically, like any other infantry:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
DetectDisguise=no       ; boolean

[AI]
AIDetectDisguise=no     ; boolean, all units and buildings of the AI
```

Players still see the disguise. Neither setting changes the artwork, the color or the radar.

## Fear

Infantry lies down when it is hit, and gets up again after a while. You can turn this off, or make the infantry panic as well:

```ini title="rules.ini"
[SOMEINFANTRY]          ; InfantryType
Fearless=no             ; boolean, never lies down when it is hit
Fraidycat=no            ; boolean, panics, don't combine with Fearless
```

```ini title="art.ini"
[SOMEINFANTRY]          ; the Image of the infantry
Crawls=yes              ; boolean, no makes it faster while lying down
```

The [`Sequence`](/keys/sequence/) of the infantry needs `Down`, `Prone`, `Crawl` and `Up` for this. Without `Down`, it never lies down.

Infantry normally gets up again about 90 frames after the last hit. A player's infantry only lies down when it is standing still, but AI infantry can also lie down while moving.

While it is lying down, the [`ProneDamage`](/systems/warheads/#prone-infantry) of a warhead changes the damage that it takes.

Infantry with `Fraidycat=yes`, such as civilians, moves around at random for about 190 frames when somebody attacks it. It also lies down, so set `Crawls=no`, or it only crawls slowly.

Infantry that gets the [veteran ability](/systems/veterancy/) `FEARLESS` doesn't lie down either, unless it has `Fraidycat=yes`. The team mission [Panic](/mapping/missions/tmission-panic/) makes infantry lie down or panic, and [Unpanic](/mapping/missions/tmission-unpanic/) calms it.

### Tiberian Fiends

Infantry can behave like the Tiberian Fiend, which doesn't lie down when it is hit, but rests on Tiberium:

```ini title="rules.ini"
[SOMEINFANTRY]          ; InfantryType
Doggie=no               ; boolean
```

When such infantry is hit and at red health, it can run to Tiberium within 16 cells and lie down there. On the `Guard` mission, it also lies down if it already stands on Tiberium.

Set [`TiberiumProof=yes`](/keys/tiberiumproof/) as well, or the Tiberium damages it while it walks there. With [`TiberiumHeal=yes`](/systems/tiberium/#tiberium-healing), it also heals on Tiberium.

## Cyborgs

A cyborg survives a hit that would kill it. It loses its legs and crawls on with a quarter of its `Strength`:

```ini title="rules.ini"
[SOMEINFANTRY]          ; InfantryType
Cyborg=no               ; boolean
Fearless=no             ; boolean, set it to yes for cyborgs

[AudioVisual]
InfantryExplode=        ; AnimType, required, when it loses its legs or dies

[CombatDamage]
BerzerkAllowed=no       ; boolean, goes berserk below half of its health
```

A cyborg only survives a killing hit while it stands. Without `Fearless=yes`, it usually [lies down](/systems/capture/#fear) after the first hit, and then dies like any other infantry. With `Fearless=yes`, it crawls for the rest of its life after it has lost its legs, even if it is healed.

Some damage kills a cyborg immediately, such as from a laser fence or from walking on Tiberium. Set [`TiberiumProof=yes`](/keys/tiberiumproof/) to protect it from Tiberium.

The [`Sequence`](/keys/sequence/) of a cyborg needs `Prone`, `Crawl` and `FireProne`, with frames that show it without legs. A dead cyborg doesn't leave a corpse.

## Idle actions

Infantry that has nothing to do plays an idle animation or turns in another direction from time to time:

```ini title="rules.ini"
[AudioVisual]
IdleActionFrequency=.083 ; float, minutes at 15 fps, for all infantry
```

The time between two idle actions is random, from half of this value to twice as much.

The animations are `Idle1` and `Idle2` in the [`Sequence`](/keys/sequence/) of the infantry. With `Idle2`, the player's own infantry sometimes plays the first sound in its [`VoiceComment`](/keys/voicecomment/).

Engineers don't have idle actions on the `Guard` mission, so an engineer without orders just stands there.
