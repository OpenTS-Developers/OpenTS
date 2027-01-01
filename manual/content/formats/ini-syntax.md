---
format_id: ini-syntax
title: INI syntax
summary: How to write INI files for the game, and what to enter for each type of value.
kind: syntax
applies_to:
  - OpenTS INI files
source_files:
  - code/ini.cpp
  - code/ccini.cpp
---

```ini title="rules.ini"
[MMCH]          ; Titan
Strength=400    ; health
Armor=heavy
```

`[MMCH]` starts a section. The settings below it belong to this section, up to the next line in brackets. Each setting, or key, has its value after the `=`. Everything after a `;` is a comment, which the game ignores.

Maps are written in the same way.

## Sections and settings

- The names of sections and settings are case-sensitive: `strength=400` doesn't set `Strength`.
- Values such as `Armor=Heavy` aren't. But the section of a unit, weapon or other type has to be spelled exactly like its entry in [its list](/formats/rules-registries/#new-types).
- Spaces before and after a name or a value are ignored, but not those inside the brackets: `[ MMCH ]` is a different section.
- A value can't contain a `;`.

The game ignores lines before the first section, lines without `=`, and lines with nothing before or after the `=`.

If you don't set a key, the game normally uses its default, or the value from an earlier file. The same happens with an empty value, so `Primary=` doesn't remove a weapon that an earlier file has set. [`Primary=none`](#none) does.

## Repeats and later files

If a section appears twice in a file, the game reads both as one. If a setting appears twice in a section, the later value is used.

Some files come in pairs. The game adds the second one to the end of the first and reads both as one file:

- `artfs.ini` after `art.ini`, if Firestorm is enabled. Only their [`[Movies]`](/formats/vqa/#registering-a-movie) lists are read separately
- `sound01.ini` after `sound.ini`
- `theme01.ini` after `theme.ini`

Rules files aren't joined. They are read [one after another](/formats/multiplayer-rules/#when-they-are-read), and the map after them. Each normally changes only the settings that it contains.

The difference matters in numbered lists. `1=REAPER` under `[VehicleTypes]` in `firestrm.ini` doesn't replace `1=MCV` from `rules.ini`, because each rules file has its own numbers. But an entry under `[SoundList]` in `sound01.ini` replaces the one with the same number in `sound.ini`.

### Resetting keys

A few settings are different: if a later rules file or a map has the section but not the setting, its value is reset, normally to the default. Modders call these resetting keys. The pages of these settings say so.

Repeat a resetting key in every later rules file and map that has the section, even if you only change something else there.

## Types of values

The manual uses these names for the types of settings. If a setting is different, its page says so.

"Ignored" means that the game uses the default, or the value from an earlier file.

| Type | What to enter | Wrong values |
| --- | --- | --- |
| `boolean` | `yes` or `no`. Only the first letter matters: `y`, `t` and `1` mean yes, `n`, `f` and `0` mean no | Ignored, including `on` and `off` |
| `integer` | Whole number. `$10` and `10h` are hexadecimal and mean 16, but `0x10` is `0` | Everything after the number is ignored: `1.9` is `1`, and `50%` is `50`. Other text without a number at the start is `0` |
| `float` | Number with a decimal point, or a percentage: `50%` is the same as `0.5` | A decimal comma doesn't work: `1,5` is `1`. Ignored if it doesn't start with a number |
| `string` | Any text without `;` | |
| `filename` | With or without its extension, as the page of the setting says | |
| `RGB color` | Red, green and blue, each from 0 to 255: `255,128,0` | Ignored if there are fewer than three numbers |
| `X,Y`, `X,Y,Z` or `X,Y,width,height` | Numbers in this order, with commas between them | Ignored if a number is missing |
| `ColorScheme` | Name from [`[Colors]`](/formats/rules-registries/#colors) in the rules | Ignored |
| `AnimType`, `WeaponType`, `BuildingType` and so on | ID of the type, which is the name of its section, such as `MMCH` | Usually creates [an empty type](/formats/rules-registries/#unknown-names) with this name |
| `TechnoType` | ID of any unit or building | In a list, only the unknown one is skipped |
| `VocType` | Name of a sound from [`[SoundList]`](/formats/sound-ini/#soundlist) in `sound.ini` | Ignored. In a list, only the unknown sound is skipped |
| `VoxType` | Name of an EVA message | No message |
| `VQType` | Name of a movie from [`[Movies]`](/formats/vqa/#registering-a-movie) in `art.ini`, without `.VQA` | Ignored |
| `ThemeType` | ID of a music track, the name of its section in [`theme.ini`](/formats/theme-ini/) | The first track whose title contains this text, or no track |
| [`ArmorType`](/reference/enums/armor/), [`LandType`](/reference/enums/land-type/), [`SpeedType`](/reference/enums/speed-type/) and so on | One word from a fixed list. Only [armor types](/formats/rules-registries/#armor-types) can be added | Often treated as `none`, even if the default is something else |
| `list of integers`, `list of AnimTypes` and so on | Several values, with [commas](#lists) between them | |

### Lists

```ini title="rules.ini"
[MMCH]
Prerequisite=GAWEAP,GARADR
```

- **Don't write spaces around the commas in lists of names.** With `GAWEAP, GARADR`, the second entry doesn't work. In lists of numbers, spaces are fine.
- A list in a later file normally replaces the whole earlier one. To add an entry there, repeat all the others.
- Two commas in a row work like one: `1,,3` has only two values.

### None

`none` or `<none>` means that there is no weapon, animation or other type. It also removes one that is set by default or in an earlier file, and as the only entry it empties a list of types.

It doesn't work for countries, colors, movies or single sounds. A list of sounds can be emptied with it.

## Line breaks in text

`@` starts a new line in the tooltips of the sidebar and the map, in the text of mission briefings, and on the map selection screen. `@@` adds an empty line. Other texts, such as the name under a cameo, show the `@`.

Where `@` starts a new line, write `\@` to show an `@`, and `\\` to show a backslash. `Drop at LZ\@2@Hold` becomes:

```text
Drop at LZ@2
Hold
```

## Encoding

Save INI files as UTF-8, with or without a byte order mark. Lines that aren't valid UTF-8 are read as Windows-1252, so accented letters in old files work too. The files that the game itself writes are UTF-8 without a byte order mark.

## Debug log

If a setting doesn't seem to work, look for these messages in the [debug log](/using/debug-logging/). It lists:

- sections and settings that appear twice in a file
- `float` values, colors and coordinates that can't be read
- unknown armor types, and unknown countries in `[Sides]`
- names and texts that are too long and have been cut

It doesn't list wrong `integer` and `boolean` values, misspelled names of most types, or a value that a later file has changed.
