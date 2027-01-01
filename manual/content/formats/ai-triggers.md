---
format_id: ai_triggers
title: AI triggers
summary: The lines that set which teams the AI creates, and when.
kind: record
route: /mapping/ai-triggers/
files:
  - AI.INI
  - AIFS.INI
  - map file
section: AITriggerTypes
syntax: "<AITrigger ID>=<up to 18 comma-separated fields>"
enable_section: AITriggerTypesEnable
fields:
  - position: 1
    label: Name
    value: Any text without commas
    required: true
    note: Only shown in editors.
  - position: 2
    label: First TeamType
    value: ID of a TeamType
    required: true
  - position: 3
    label: Owner
    value: "`<all>`, or a country"
    required: true
    note: Only checked in missions. With `<none>` or an unknown country, the AI trigger isn't used there.
  - position: 4
    label: Tech level
    value: "`0`"
    required: true
    note: Has no effect. The `TechLevel` of the units in the TaskForces is used instead.
  - position: 5
    label: Condition
    value: "`-1` to `4`"
    required: true
    note: "See [Conditions](/mapping/ai-triggers/#conditions)."
  - position: 6
    label: Counted type
    value: "ID of a unit or building, or `<none>`"
    required: true
    note: "Only for the conditions `0` and `1`."
  - position: 7
    label: Number and comparison
    value: 16 hexadecimal digits
    required: true
    note: "See [Number and comparison](/mapping/ai-triggers/#number-and-comparison)."
  - { position: 8, label: Starting weight, value: "Whole number, `0` or higher", required: false, note: "See [Weights](/mapping/ai-triggers/#weights)." }
  - { position: 9, label: Minimum weight, value: "Whole number, `0` or higher", required: false }
  - { position: 10, label: Maximum weight, value: "Whole number, `0` or higher", required: false }
  - { position: 11, label: Skirmish, value: "`1` or `0`", required: false, note: "With `0`, the AI trigger is only used in missions." }
  - { position: 12, label: Unused, value: "`0`", required: false }
  - { position: 13, label: Side, value: "Position of the side in `[Sides]`, counted from `1`, or `0` for all sides", required: false }
  - { position: 14, label: Base defense, value: "`0`", required: false, note: "Has no effect. Set [`IsBaseDefense`](/keys/isbasedefense/#scope-teamtype) on the TeamTypes instead." }
  - { position: 15, label: Second TeamType, value: "ID of a TeamType, or `<none>`", required: false, note: "The AI creates a team of each. It can be the same as the first if its `Max` is at least `2`." }
  - { position: 16, label: Easy, value: "`1` or `0`", required: false, note: "The difficulty level of the mission, or of the AI in skirmish and multiplayer." }
  - { position: 17, label: Medium, value: "`1` or `0`", required: false }
  - { position: 18, label: Hard, value: "`1` or `0`", required: false }
key_scopes:
  - applies_to: AITriggerType
source_files:
  - code/aitrig.cpp
  - code/init.cpp
  - code/scenario.cpp
---

Each line in `[AITriggerTypes]` is an AI trigger. It sets one or two TeamTypes and when the AI can create teams of them. The AI regularly [chooses one](/systems/ai-team-production/#ai-triggers) of its AI triggers at random.

The easiest way to write these lines is to use a map editor such as the [World-Altering Editor](https://github.com/CnCNet/WorldAlteringEditor).

:::danger
Every TeamType in an AI trigger needs a [`TaskForce`](/keys/taskforce/), or the game crashes when a map is loaded. It also needs a [`Script`](/keys/script/), or the game crashes when the team starts.
:::

## Example

With this line, the hard GDI AI can create two teams that attack harvesters if the enemy has at least two:

```ini title="ai.ini"
[AITriggerTypes]
074AC080-G=H_GDI harvester attack 1,07E7F400-G,<all>,0,0,HARV,0200000003000000,40,40,40,1,0,1,0,07E7F400-G,0,0,1
```

| Field | In the example | Meaning |
| --- | --- | --- |
| ID | `074AC080-G` | Different for each AI trigger, at most 23 characters |
| Name | `H_GDI harvester attack 1` | |
| First TeamType | `07E7F400-G` | Creates a team of this type |
| Owner | `<all>` | In missions, any house can use it |
| Tech level | `0` | No effect |
| Condition | `0` | The enemy has a certain number of units |
| Counted type | `HARV` | Harvester |
| Number and comparison | `0200000003000000` | At least 2 of them |
| Starting weight | `40` | |
| Minimum weight | `40` | |
| Maximum weight | `40` | All three are the same, so the weight never changes |
| Skirmish | `1` | Also used in skirmish and multiplayer |
| Unused | `0` | |
| Side | `1` | Only for the first side, GDI |
| Base defense | `0` | No effect |
| Second TeamType | `07E7F400-G` | Creates a second team of the same type |
| Easy, Medium, Hard | `0,0,1` | Only for the hard AI, or in missions on hard |

Always write all 18 fields, and don't leave one empty. The game skips empty fields, so all the following ones would move up by one. A new AI trigger that ends before the Skirmish field isn't used in skirmish or multiplayer. Use `<none>` if there is no second TeamType, and `0` for fields that have no effect.

## Conditions

| Condition | Is true | Fields it needs |
| --- | --- | --- |
| `-1` | Always | None |
| `0` | If the enemy has a certain number of units or buildings of the specified type | Counted type, Number and comparison |
| `1` | If the AI itself has a certain number of units or buildings of the specified type | Counted type, Number and comparison |
| `2` | If the enemy has less than 100 power left over, or low power | None |
| `3` | If the enemy has low power | None |
| `4` | If the enemy has a certain number of credits, including stored Tiberium | Number and comparison |

If a condition doesn't need the type, write `<none>`. If it doesn't need the number, write `0000000000000000`.

The enemy is always the one that the AI wants to attack at the moment, not any other player ([AI behavior](/systems/base-attacked/)). Without an enemy, only `-1` and `1` can be true, and only for AI triggers with [defensive teams](/systems/ai-team-production/#defensive-teams).

Units inside transports and types with [`DontScore=yes`](/keys/dontscore/) don't count. If you make a mistake in the ID, the number is `0`.

You can only set one counted type. If GDI and Nod have different versions of a unit, write an AI trigger for each.

## Number and comparison

You can copy the most common values:

| Value | Meaning |
| --- | --- |
| `0100000003000000` | At least 1 |
| `0200000003000000` | At least 2 |
| `0500000003000000` | At least 5 |
| `0100000000000000` | Less than 1, so none |
| `e803000003000000` | At least 1000, for credits |
| `b80b000003000000` | At least 3000, for credits |

The first 8 digits are the number. To write another one, convert it to a hexadecimal number with 8 digits, and put its four pairs of digits in reverse order: 3000 is `00000bb8`, so write `b80b0000`.

The other 8 digits are the comparison:

| Digits | Comparison |
| --- | --- |
| `00000000` | Less than the number |
| `01000000` | At most the number |
| `02000000` | Exactly the number |
| `03000000` | At least the number |
| `04000000` | More than the number |
| `05000000` | Any other number |

Editors write 48 more zeros after these 16 digits. They have no effect.

## Weights

An AI trigger with twice the weight is chosen twice as often. The weight starts at the first of its three fields. Then it [goes up and down](/systems/ai-team-production/#weights) with the results of the teams, but never below the minimum or above the maximum.

- Set the minimum to at least `1`. With a weight below `1`, the AI trigger is never chosen, so it usually can't recover either.
- If all three values are the same, the weight never changes.

## AI triggers in maps

The game loads the AI triggers from `ai.ini`, then from `aifs.ini` if Firestorm is enabled, and then from the map. The ones from the first two files are already enabled. A new one in a map also has to be enabled there:

```ini title="map file"
[AITriggerTypesEnable]
SOMETRIGGER=yes         ; ID of the AI trigger
```

A line in the map with the same ID as an AI trigger from `ai.ini` replaces it and is already enabled.

In missions, you can turn off an AI trigger from `ai.ini` with `no`. In skirmish and multiplayer, `no` works like `yes`. To turn one off there, copy its line into the map and set the Skirmish field to `0`. To turn off all that the map doesn't define itself, use [`IgnoreGlobalAITriggers=yes`](/keys/ignoreglobalaitriggers/).
