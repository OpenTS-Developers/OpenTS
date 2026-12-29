---
title: How to read the manual
description: "How to find a setting or a topic, and what the fields, brackets and INI blocks on the pages mean."
---

## Finding a page

If you know the name of a setting, hotkey or trigger action, use the search. It also finds words in the text of the pages. Put an exact phrase in `"quotes"`, and choose a part of the manual, such as **INI reference**, if there are too many results.

Otherwise, start here:

| What you need | Where it is |
| --- | --- |
| How to set up something in the game, such as a superweapon or a harvester, with all of its settings | [Features & systems](/systems/) |
| All settings of a type or section, such as vehicles or `[General]` | [INI reference](/reference/), under [Rules](/reference/rules/), [Art](/reference/art/) or one of the other files |
| Trigger events and actions, and the missions, scripts and task forces of teams | [Mapping](/mapping/) |
| What a file contains, or how to add an entry to a list such as `[VehicleTypes]` | [Formats](/formats/) |
| Hotkeys | [Commands](/commands/) |
| Installing the game, command line options, and moving a mod to OpenTS | [Using OpenTS](/using/) |
| What is different in a new version | [Changes](/changes/) |
| What a word means | [Glossary](/glossary/) |

If you want to add something new, start with its page under Features & systems. Most things need several settings, and the page of a single setting doesn't show all of them.

## Pages of settings

The fields at the top say where a setting goes and what to enter:

- **Applies to** is the type of unit, building or other section that can have the setting.
- **File** and **Section** are the place for it.
- **Value** is the [type of value](/formats/ini-syntax/#types-of-values). If it is a link, it leads to a list of the possible values, where **Input** is what to enter. `class` means the ID of something else, such as a weapon, an animation or a tag, and `typelist` a list of IDs.
- **When omitted** is the [default](/how-to-read/#defaults).
- **Read order** is on settings that can be in several places. If you use more than one, it says which value counts.

Settings are case-sensitive, so write them exactly as in the title of the page.

### Sections

If the name of the section is in angle brackets, replace it with your own:

| On the page | In your file |
| --- | --- |
| `[General]` | Exactly this section |
| `[<ObjectType ID>]` | The section of the unit, building, weapon or other type, such as `[MMCH]` for the Titan |
| `[<Image ID>]` | The section in `art.ini` with the name that is set as [`Image`](/keys/image/) in `rules.ini`. Without `Image`, it normally has the same name as in `rules.ini` |

### Defaults

**When omitted** says what happens if the setting is in none of your files. A value such as `0` or `yes` is the default itself, and `(empty)` means no text. Instead of a value, there can be one of these labels, usually with a note that explains it:

| Label | Default |
| --- | --- |
| Inherited | The value of another setting |
| Computed | Is calculated, or comes from something else, such as the name of the section |
| Context-dependent | Different from case to case, such as for infantry and vehicles |
| Not documented | The manual doesn't say what happens |

In the list of [all INI keys](/reference/all/), **Varies by type** means that the setting has several parts whose defaults are different. With **Partially documented**, the default of some parts is missing.

### Settings with several parts

Some settings do different things in different sections. Their page has one part for each, with its own fields, default and text. For example, [`Power`](/keys/power/) is the power of a [building](/keys/power/#scope-buildingtype), but the damage of a [Tiberium type](/keys/power/#scope-tiberium).

## INI blocks

The pages under Features & systems show the settings that belong together in a block:

```ini title="rules.ini"
[SOMEVEHICLE]           ; UnitType
Harvester=no            ; boolean, yes: collects Tiberium
Storage=0               ; integer, units of Tiberium it can hold, at least 1
Dock=                   ; list of BuildingTypes, where it unloads
```

- The file is above the block.
- Replace names such as `[SOMEVEHICLE]` with the ID of your own unit, building or weapon.
- **Most values are the defaults, not a recommendation.** If the feature needs another value, the comment or the text says so. With the block above, the vehicle isn't a harvester yet. The comments say which value turns something on. If there is nothing after the `=`, the setting has no default, or the comment says what it is.
- The comment after the `;` starts with the type of value, such as `boolean` for `yes` or `no`. The table of [types](/formats/ini-syntax/#types-of-values) explains them.
- `UnitType` only means vehicles. `TechnoType` means all units and buildings.

Blocks with a real unit, building or weapon, such as `[MMCH]`, or with a comment such as `; example vehicle` are examples. Their values aren't the defaults.

## Triggers and teams

The pages of trigger [events](/mapping/events/), trigger [actions](/mapping/actions/) and [team missions](/mapping/missions/) have other fields:

- **Number** is what you enter in the map or script for this event, action or mission. Map editors show it too.
- **Parameters** are the values that it needs, such as a house or a waypoint. If one is a link, it leads to a list of all allowed values.
- **Attachment** is where the [tag](/systems/trigger-springing/#tags) of the trigger can go. For events, read the text of the page before you place the tag, because some only work in one of the places in this field.

[Triggers in maps](/formats/scenario-triggers/) and [Scripts](/mapping/scripts/) show where the numbers go in a line.

## Releases and history

A label such as **Added in** or **Changed in** at the top of a page says in which version of OpenTS a setting was added or last changed. **History** at the end of the page links to the notes about these changes. If only one part of a setting is new, there may be no label at the top, so check **History** at the end of the page.

Under [Changes](/changes/), the changes marked as **Breaking** can affect existing mods. Read them before you switch to a new version.
