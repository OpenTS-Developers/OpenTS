---
format_id: multiplayer-rules
title: MPLAYER.INI
summary: Rules that only apply to skirmish and multiplayer, so that missions don't change.
kind: file
source_files:
  - code/rules.cpp
  - code/init.cpp
  - code/deploymentconfig.cpp
filenames:
  - MPLAYER.INI
  - MPLAYERFS.INI
related:
  - type: format
    id: rules-registries
  - type: format
    id: opents-ini
---

`mplayer.ini` contains rules for skirmish and multiplayer. Missions don't use it, so you can change the balance of these matches without changing the campaign:

```ini title="mplayer.ini"
[MMCH]                  ; Titan
Strength=450
Cost=900
```

It is written like `rules.ini`, but only needs the settings that are different, and the [resetting keys](/formats/ini-syntax/#resetting-keys) of the same section. It can also add [new types](/formats/rules-registries/#new-types).

`mplayerfs.ini` is the same for Firestorm: the game only uses it when Firestorm is enabled. Both files are optional, and [`opents.ini`](/formats/opents-ini/#the-files-it-reads) can give them other names.

## When they are read

The game reads both files when it starts, so restart it after a change. In each match, it uses the rules in this order:

1. `rules.ini`
2. `langrule.ini`
3. `firestrm.ini`, with Firestorm
4. `langfs.ini`
5. `mplayer.ini`
6. `mplayerfs.ini`, with Firestorm
7. the [map](/systems/mission-settings/#rules-in-maps)

If several of them have the same setting, the last one is used. So a value in `mplayer.ini` also replaces the one from `firestrm.ini`. If Firestorm needs a different value, enter it in `mplayerfs.ini`.

## What they cannot do

A few settings are only read from certain files:

| Setting | Where to enter it |
| --- | --- |
| [Theaters](/formats/rules-registries/#theaters), both the list and their sections | `rules.ini` or `firestrm.ini` |
| `[Maximums]` | `rules.ini` |
| `[VariableNames]`, the names of global variables | `rules.ini` |
| `ToTile` of [pavement](/systems/base-adjacency/#pavement) | `rules.ini` |
| [New countries](/systems/countries/#new-countries) that players can choose | `rules.ini` |
| [New sides](/systems/countries/#new-sides) with their own sidebar and EVA | `rules.ini` |
| The [options](/systems/starting-forces/#default-options) that the menus select first, in `[MultiplayerDefaults]` | `rules.ini` or `mplayer.ini`, but not `mplayerfs.ini` |

## Same files for everyone

All players in a match need the same rules files. In a LAN game, a player can't join with another version of the game, or if one of these files is different from the host's:

- `rules.ini` and `mplayer.ini`
- `art.ini` and `ai.ini`
- with Firestorm, also `firestrm.ini`, `mplayerfs.ini`, `artfs.ini` and `aifs.ini`

Different comments don't matter, but the order of the sections and settings does, so give everyone a copy of the same files. The game doesn't compare `langrule.ini` and `langfs.ini`. Only use `langfs.ini` for [translated names](/using/configuration-files/#translations), because other differences can make the match go out of sync.

If a client starts the match, the game doesn't compare any files. With different rules, the match can go out of sync.
