---
format_id: powerups
title: Crate powerups
summary: "The lines that set how often each type of crate appears, its animation, and numbers such as the amount of money."
kind: record
files:
  - RULES.INI
  - LANGRULE.INI
  - FIRESTRM.INI
  - LANGFS.INI
  - MPLAYER.INI
  - MPLAYERFS.INI
  - map file
section: Powerups
syntax: "<crate result>=<shares>[,<AnimType ID>[,<water>][,<data>]]"
fields:
  - { position: 1, label: Shares, value: "Whole number, `0` or higher", required: true, note: "The higher the number, the more often this crate type appears. `0`: never appears at random." }
  - { position: 2, label: Animation, value: "ID of an animation, or `<none>`", required: false }
  - { position: 3, label: Allowed on water, value: "`yes` or `no`", required: false, note: "Can be skipped, which is the same as `no`. The number is then the third field." }
  - { position: 4, label: Number, value: "Number with decimals, or a percentage", required: false, note: "Its meaning depends on the [crate type](/systems/crates/#contents)." }
source_files:
  - code/rules.cpp
  - code/powerup.cpp
  - code/const.cpp
  - code/cell.cpp
---

Each line in `[Powerups]` is for one of the fixed [crate types](/reference/enums/crate/). You can't add new ones.

```ini title="rules.ini"
[Powerups]
Armor=33,ARMOR,yes,2
```

| Part | In the example | What to enter |
| --- | --- | --- |
| Crate type | `Armor` | One of the [crate types](/reference/enums/crate/) |
| Shares | `33` | How often this type appears, compared with the others |
| Animation | `ARMOR` | ID of an animation in `[Animations]`, or `<none>` |
| Allowed on water | `yes` | `yes` if [crates on water](/systems/crates/#crates-on-water) can give this in skirmish and multiplayer, otherwise `no` |
| Number | `2` | What the [crate type](/systems/crates/#contents) needs, here the multiplier for the armor. `50%` is the same as `0.5` |

The original lines don't have the field for water: in `Armor=33,ARMOR,2.0`, the number comes directly after the animation. Both forms work. Without the field, the type isn't allowed on water.

The animation has to be in `[Animations]` of the same file or an earlier one, or none is played. A `Unit` crate that gives a vehicle plays no animation.

Don't leave a field empty. In `Money=40,,500`, the game uses `500` as the animation. Write `Money=40,<none>,500` instead.

## Shares

In skirmish and multiplayer, the chance of a type is its shares divided by the shares of all types together. They don't have to add up to 100.

:::danger
Don't use negative shares, and give at least one type more than `0`. Otherwise, the game can crash when a crate is picked up. To play without random crates, turn off the [game option](/systems/starting-forces/#game-options) Crates.
:::

A type with `0` shares can still be used for [crates in missions](/systems/crates/#campaign-crates), so give it its number anyway. And players can still get money or a vehicle instead of another type.

## Several files

A [later rules file](/formats/multiplayer-rules/#when-they-are-read) or a map can have its own `[Powerups]` section. **Repeat all types that should appear**, even if you only want to change one. A type that is missing in this section gets `0` shares, no animation, and isn't allowed on water.

In the lines that you repeat, you can leave out the number, or the animation and the number. They then stay the same as in the earlier file, but the type is no longer allowed on water unless you repeat the `yes`.
