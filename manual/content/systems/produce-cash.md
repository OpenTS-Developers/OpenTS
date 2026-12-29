---
title: Cash production
summary: "How to make buildings that pay their owner credits or give a bonus when they are captured, and what stops the payments."
category: buildings-economy
keys:
  - ProduceCashAmount
  - ProduceCashBudget
  - ProduceCashDelay
  - ProduceCashResetOnCapture
  - ProduceCashStartup
  - ProduceCashStartupOneTime
related:
  - type: system
    id: tiberium
  - type: system
    id: capture
  - type: system
    id: power
---

A building, such as an oil derrick, can pay its owner credits. It can make [regular payments](/systems/produce-cash/#regular-payments), give a [bonus when it is captured](/systems/produce-cash/#capture), or both.

## Regular payments

Regular payments need both an amount and a delay:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
ProduceCashAmount=0     ; integer, credits, a negative number takes them instead
ProduceCashDelay=0      ; integer, frames between payments, set it above 0
ProduceCashBudget=0     ; integer, credits, total per building, 0 is no limit
```

The credits don't need any [silos](/systems/harvesting/#silos). Each building has its own delay and budget.

A building neither pays nor takes credits while its owner is neutral. An owner is neutral if its country has [`MultiplayPassive=yes`](/keys/multiplaypassive/), such as `Neutral` or `Special`.

If a building of the player is under the shroud at the start of a mission, the first delay only starts when they discover it.

These settings have no effect on an [upgrade](/keys/powersupbuilding/).

## Capture

A player who captures a building from a neutral owner can get a bonus at once:

```ini title="rules.ini"
[SOMEBUILDING]                ; BuildingType
Capturable=no                 ; boolean
ProduceCashStartup=0          ; integer, credits, the bonus
ProduceCashStartupOneTime=no  ; boolean, pays only one bonus per building
ProduceCashResetOnCapture=no  ; boolean, each capture refills the budget
```

An owner is neutral if their country has [`MultiplayPassive=yes`](/keys/multiplaypassive/). On a skirmish or multiplayer map, give the building to `Neutral`, not to `Special`. Everyone is allied with `Special` there, so engineers can't capture its buildings.

Capturing the building from another player or the AI pays no bonus, but the new owner gets its [regular payments](/systems/produce-cash/#regular-payments) if its budget isn't used up.

The trigger actions [Change House](/mapping/actions/taction-change-house/) and [All change house](/mapping/actions/taction-all-change-house/) count as captures too, and they don't need `Capturable`.

## AI

The AI gets the same payments and bonuses as a player. But in skirmish and multiplayer, its engineers normally ignore neutral buildings unless a [team mission](/mapping/missions/tmission-spy/) sends them there.

When the AI captures a building in skirmish or multiplayer, it normally sells it immediately. To make it keep the building, don't set a [`Buildup`](/keys/buildup/) in `art.ini`. Players can't sell or undeploy the building then either.

## Low power

With [`Powered=yes`](/keys/powered/), a building stops its regular payments during [low power](/systems/power/), while it is switched off, and while it is disabled by an [EMP](/systems/emp-pulse/). Low power stops them even if the building itself uses no power. Afterward, the delay continues where it stopped.

With `Powered=no`, which is the default, none of this stops the payments.
