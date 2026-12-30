# Page types

[Manual style](STYLE.md) is for every page. This file has the rules that only some of them need: read the section for your type of page. Where the two differ, the rules here win. But they don't ask you to add something to a page that [already says enough](STYLE.md#stop-when-the-reader-knows-what-to-set).

## Key pages

Many readers find a key in somebody else's mod, search for it and land on its page without having read anything else. They have to find out there what the key does, what else has to be set, and when it works.

**Keys that are set together share a section of their system page.** The site shows this section on the page of each of them, under the key's own text, and highlights the key in it. The file of the key only says which one it is: `section: transports#boarding`. So the explanation is written once, and [System pages](#system-pages) says how.

- **The key's own text comes first and says what only concerns this key:** what a higher value or `0` does, a limit, a surprising default, an exception. Begin with what most readers need. Most keys need no headings or INI block.
- Don't repeat what the section says. If nothing is left, leave the text empty.
- **The key's own text has to make sense after the `summary` alone.** It follows directly under it, and the section comes later. So don't say the `summary` again, and don't use a word that only the section explains.
- Choose the section where a modder would set the key up. It has to have the key in its INI block, or the site doesn't build. For numbered copies, such as `ActiveAnimTwoX`, the line of the first one is enough: write only `ActiveAnimX` into the block, and say once that the others work the same.
- **A key that is set for two different things gets both sections,** the more common one first: `CloakRadiusInCells` is the size of a cloak generator's field on one building and the range of a sensor array on another. In the file, that is `section: [cloaking#cloak-generators, cloaking#sensor-coverage]`. Two is the most. If another feature only uses the value, one section is enough.
- A key that is alone in its section shows it too, so that nothing is written twice. Only a key that no section explains has just its own text.
- A key that does nothing gets the `summary` "Does nothing." and one short sentence that says what to use instead, or that it can be left out. The text and the blocks of other pages don't mention it. If it only does nothing in some places, explain the ones where it works.
- Under the name of a key, the site links every system page that has it in its `keys` list. Don't add these to `see_also`, and don't write a sentence just to mention them.
- When a key does different things for different objects, the text of each file only explains its own case. The `label` is the heading of that part. It only says what the key is set on, in the plural: "Animations", "Weapons", "Countries". A value in the global rules is a "Global default" if a single unit, weapon or country can replace it, and a "Global setting" if not. The reader already knows the key, so don't describe it again: "Animations", not "Animation bounce sound". If two parts would get the same `label`, say in one to three words what differs.
- **Each part gets its own `summary`,** which the site shows right below the facts of this part and in the tables. It says what the key does for the things in the heading and nothing about the other parts. If two parts mean the same, their descriptions may be nearly the same.
- **If the value has a unit, the `summary` ends with it:** "in minutes at 15 fps", "in leptons". Numbers in the text make no sense without it.
- The file of the key itself only has a `summary` that joins them, for the search and the list of all keys. It has no text: what matters for several parts stands in the first one where the reader needs it.

## Trigger actions, events and team missions

- Say what it does in the mission and what the parameter means.
- Several parameters each get their own entry in `valid_values`, in the order of the line. A house is "the number of a country or a `[spawn house](/formats/scenario-objects/#spawn-houses)`", with the link.
- When there is something to enter, show a whole line and say which field to change. An event without a parameter needs no example.
- `caveats` are shown as a warning below the text. Use them for what everyone who picks this action or event has to know.

## Hotkey commands

Say what the player gets from it, then what repeated presses do if that matters.

## System pages

A system page has one or more topics. **A topic is one thing that a modder wants to add or change,** such as transports or cloak generators. It has a single name that somebody would search for, without an "and", and its settings are usually set together. How many there are doesn't matter.

The `summary` says what a reader can look up on the page: "How units get in and out of transports, and what happens to them when one is destroyed." Don't describe the units: "Vehicles that carry other units" helps nobody to decide whether this is the right page.

**Each topic starts with what the feature does,** in one to three sentences, followed by a block with its settings. If every player knows what it does, as with power plants, don't explain it. One short sentence that leads to the block is enough then: "These settings make a building a power plant:"

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
Passengers=0            ; integer, space for passengers
SizeLimit=1             ; integer, Size of the largest passenger that fits
EnterTransportSound=    ; VocType, when a passenger gets in
```

- **The value is the default.** Leave it empty if there is none. If the default depends on something, say so in the comment.
- **The comment starts with the type,** in the words listed under [Types](#types). After that, say in a few words what the setting does or when it applies, unless the text below explains it: for many settings, the comment is all that the page says about them. It has to make sense without the text: "yes: SHP can be a loose file", not "yes for a loose file". Keep every line under 80 characters, so that nobody has to scroll sideways.
- **If a value has to fit another setting, say so in the comment:** `; float, cells, less than Range`. Then the text doesn't need a warning, and the page of the key says what goes wrong otherwise.
- **If the feature needs a value other than the default, say what that value does:** `Turret=no ; boolean, yes: has a turret`, not "has to be yes". Write "required" only on an empty setting, since `no ; boolean, required` looks as if `no` is right. If a comment could describe either value, start it with `yes to` or `yes:`.
- Begin with the settings that the feature doesn't work without. Those that only change how it looks or sounds come last, but don't leave them out: a setting that is missing here is hard to find.
- Placeholders say what type of section it is, such as `[SOMEWEAPON]`. Use one block for each file.
- Repeat a setting from another topic only if this one doesn't work without it, or if the setting does something different here. Leave out settings that do nothing.

**The text then explains what the block can't show:** how the settings work together, and what the player sees. Don't go through the settings one by one. If the comment says enough, the text doesn't mention the setting at all.

**Divide a topic into sections of settings that are set together,** each with its own block. The start of the topic is the first section, and its block has the settings that the feature doesn't work without. A small topic needs no others. The site also shows these sections on the [pages of their keys](#key-pages), to readers who see nothing else of the system page:

- Usually up to five settings, and about 120 words of text.
- Start with what the feature does in the game, not with a setting: "Infantry can get into a vehicle with free space", not "`Passengers` limits this".
- The section has to work alone. If its feature needs a setting that another section or topic explains, that setting is in its block too, and the comment says which value it needs. For example, vehicles only harvest veins on overlays with `Land=Weeds`, so `Land=Clear ; LandType, set it to Weeds` is in the block about harvesting, even though another section describes the overlay.
- Name what the section needs from others, and link to it: "The building also needs `Factory=UnitType`."
- Anything that only helps with one of the settings belongs on the page of that key. What has nothing to do with setting anything, such as what the AI does or what allies can see, gets a section of its own without a block.

Put each fact where the reader would look for it. That players can load allied transports belongs under "Boarding", not above the first heading. An [example](STYLE.md#examples) goes in the section that it is about. Each section starts with its main point.

The same rule often works differently for different cases, so prepare more:

1. **Decide on the sections only when you know all cases** from your [notes](STYLE.md#facts), including the settings that change the usual rule.
2. **Follow each normal use from beginning to end:** the unit appears on the sidebar, is ordered, paid for, delayed by low power, finished, and leaves the factory. What can stop it at each step, and what happens then?
3. **When cases share most of a rule, compare them first.** Put the condition that changes the result next to that result. A table often shows the differences best.
4. **At the end, read all places that describe the same thing together.** Someone who reads only one of them should expect the same result.

Keep formulas and thresholds that people calculate with. A long page is fine when each section answers a question that a modder really has.

## Types

Use these names in settings blocks and wherever else a page gives the type of a setting. The type is what the modder enters, not how the code stores it: `PowersUpBuilding` is stored as text, but it is a `BuildingType`.

| Type | What to enter |
| --- | --- |
| `boolean` | `yes` or `no` |
| `integer` | Whole number |
| `float` | Number with decimals, or a percentage such as `50%` |
| `string` | Any text |
| `filename` | Name of a file. Say whether the extension belongs to it |
| `RGB color` | `R,G,B`, each from 0 to 255 |
| `ColorScheme` | Name from `[Colors]` |
| `X,Y` or `X,Y,Z` | Numbers in this order |
| `X,Y,width,height` | Numbers in this order |
| `AnimType`, `WeaponType`, `BuildingType` and so on | Name of a section of this type |
| `TechnoType` | Any unit or building |
| `VocType` | Name of a sound |
| `VoxType` | Name of an EVA message |
| `ArmorType` | Name of an armor type |
| `VQType` | Name of a movie |
| `ThemeType` | Name of a music track |
| `LandType`, `SpeedType` and so on | One value from a fixed list |
| `list of integers`, `list of AnimTypes` and so on | Several, with commas between them |

- Units of measure follow after a comma, always in the same words: `integer, frames`, `float, minutes at 15 fps`, `float, cells`, `integer, leptons`, `integer, degrees`, `integer, credits`. Only give one if the value itself is that many. Otherwise say which way it works: `integer, higher is slower`.
- So does a range, if other values don't work: `integer, 0 to 100`. If the default is outside this range, say what to do instead, or the line contradicts itself: `SomeRate=0 ; integer, set it to 1 or more`.
- If only a few words are allowed and no page lists them, put them in place of the type: `; none, left or right`.

## Format pages

- The site shows the `fields` from the frontmatter as a table above the text. Give every field a short name that says what it is ("Counted type", not "Condition object"), and use these names everywhere. If a page has no `fields`, put the tables in the text and choose the names yourself. Fields that mean something else for every entry get neutral names, such as "Extra 1", with a link to the pages that explain them.
- Explain a real line from the original game in one table with a row per field: its name, the value in the example, and what to enter there. If the format has lines with a different structure, do this for each kind.
- Write what the reader has to enter ("`<none>`", "the unit or building", "how many"), not "Used", "Unused", "Yes" or "No".
- For values that are hard to put together, such as hexadecimal numbers, first give a table of common ones to copy, then explain how to make others.
- When a number is a position in a list of types, such as `[BuildingTypes]`, say that it is counted from `0`, that the labels in front of the entries don't matter, and that new entries belong at the end.
- When a map editor writes the format, recommend one near the top: "a map editor such as the [World-Altering Editor](https://github.com/CnCNet/WorldAlteringEditor)". Don't recommend FinalSun, because it will probably not be updated for OpenTS. Never mention the game's built-in editor in the manual. Nobody can open it.
- A file that consists only of sections and keys, such as `theme.ini`, starts with a small working example, followed by the settings a modder needs first. Names that the game looks for in the file belong on the page too.

## Change notes

The release notes list only the titles. The text has a page of its own. Not every change [needs a note](AUTHORING.md#lifecycle-records).

- **Title:** what a reader can do now or which problem is gone, in words that make sense in a long list. Leave out backticks, because they are not rendered. How it starts depends on the change:

| Start | For | Example |
| --- | --- | --- |
| Fix | A bug, named by what the player saw. Only if mods need no change | Fix the sidebar flicker after loading a save |
| Add | Something new, such as a setting, hotkey, option or trigger action | Add hotkeys to change the game speed |
| Allow | Something that is now possible, usually with "to" | Allow the AI to build naval yards and ships |
| A whole sentence | Anything that now works differently or is removed | Sensor arrays no longer work while they are disabled |

If a change adds something and also changes how existing mods or games work, use the whole sentence when players notice the change without doing anything.

- **Text:** what happened before, what happens now, and what to change in a mod, usually in one to three short paragraphs. If a note covers several things, give each its own paragraph.
- A new setting doesn't need an example here. Link to its page.
- Don't repeat the title, describe the code, or tell how the change was developed. Leave out what stays the same, unless a reader would expect it to change.
- Put what existing mods or maps have to change into `migration`. If the change isn't a breaking one, so that the note can't have that field, say it in the text.
- Write a credit line only when the names in `credit` don't make clear who did what.
- When a note is for people who write a client or a tool, keep every fact and all file, field and option names.

> **Before:** Lose a sensor array's coverage while it is out of service
>
> **After:** Sensor arrays no longer work while disabled
>
> Buildings with `SensorArray=yes` still sensed cloaked units while they were switched off, disabled by an EMP or low on power. Now they don't.

## Specification pages

These are technical documentation for people who write a client, a launcher or a tool that has to work with OpenTS. They build their program from the page, so a missing detail becomes a bug in it:

- `formats/`: `launch-request`, `spawn-ini`, `capture-ini`, `stats-dmp`, `save-games`, `mix`, `shp`, `vxl-hva`, `aud`, `vqa` and `scenario-terrain`
- everything in `internals/`, which is for people who work on the engine and may assume that they know C++ and the repository

Treat any other page that is clearly written for programmers the same way. The rules for words, sentences, headings and format pages still apply, with these differences:

- **Don't cut facts.** Keep every field, type, size, order, default, limit, error and exit code, and what happens with a missing or wrong value, even in cases that are rejected. Drop only repetition, wrong statements and code details that no other program can notice. Add what is missing when a program needs it.
- **Be exact.** Write "must", "always" and "never" where they are true. Don't round or simplify.
- When another specification or a schema file in the repository has the details, link to it. Types, limits and defaults of this format stay on the page.
- Technical terms are fine: byte offsets, "little-endian", "UTF-8", "CRC".
- Avoid "you" and "your". Say which program does what: "the launcher writes the file, and the game deletes it". For something the programmer has to do, a plain instruction is enough: "Always check the result file."
- Order: what the file is for and who writes and reads it, the steps that the other program has to take, a complete example that works, the reference in tables, errors and versions. For a binary file, the example is a readable form and the command that turns it into the file. Show the output as well as the input.
