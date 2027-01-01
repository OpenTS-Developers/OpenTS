# Authoring the OpenTS manual

Before you add or change a page, read [Style](STYLE.md) and the section for your type of page in [Page types](PAGE-TYPES.md).

## Workflow

1. Run `python manual/tools/manage.py update`.
2. Find out which page the fact [belongs to](#choose-the-fact-owner). Look at the page, the pages it links to, and the code.
3. If the page doesn't exist, create it with `scaffold`. `python manual/tools/manage.py scaffold --help` shows the types. Only pages in `content/internals/` have to be created by hand.
4. Write it, and [check the facts](#evidence) in the code.
5. If players or modders can notice a change in the engine, add or correct the [change note](#lifecycle-records).
6. Look at the page with `serve`, in a wide and a narrow window if you changed the layout. It only starts if the checks find no errors, such as a `TODO:` that is left.
7. [Let somebody read it](#have-the-page-read-by-someone-who-has-not-read-the-source).
8. Run `python manual/tools/manage.py check`, with [`--base-ref`](README.md#commands) if you have already committed something. Then look through your changes for files that don't belong there.

Don't run `update` twice at the same time. If one of them fails because of this, run it again.

## Generated and authored material

`update` creates these files from the source code. Never change them by hand:

- `data/ini-keys.yaml`: all INI keys, with their file, section and type of value
- `data/scripting.yaml`: trigger actions, trigger events and team missions
- `data/commands.yaml`: hotkeys, fixed keys and command line options

You can rely on the names, sections, types and numbers in them. They don't say what a key does, or what happens without it. Their `default_candidate` is only a guess.

If one of these files is wrong, the tools or `data/adjudications.yaml` have to be corrected, see [Maintaining](MAINTAINING.md#generation-and-validation). Don't write around it on the page.

## Choose the fact owner

Each fact is on one page, and other pages link to it. [Facts from other pages](STYLE.md#facts-from-other-pages) helps with choosing between a key page and a system page.

| Type of page | Contents |
| --- | --- |
| Key | What one INI key does, and what only concerns this key |
| System | A part of the game with all its settings, such as cloaking |
| Enum | A fixed list of values, such as the armor types |
| Scripting | One trigger action, trigger event or team mission |
| Command | One hotkey or fixed key |
| Format | The structure of a file or an INI section, and where the game looks for it |
| Setup & porting | Installing, settings, saves, porting mods and solving problems |
| Guide | Step-by-step instructions for one task |
| Internal | How the engine works, for people who change it |

Lists that a mod can extend, such as weapons, houses and sounds, are formats and not enums.

### Command line options

All command line options are on one page, `content/using/command-line.md`. For a new option, copy a similar entry in `data/command-adapters.yaml` and change it. Until then, `update` fails. The site shows the option from this entry: its `description` is one sentence that says what the option does, and its `group` determines the section.

If an option needs more text, write it into `content/commands/<name>.md`, without headings. Link to an option with `/using/command-line/#<name>`. The name is the `route_id` of the option in `data/commands.yaml`, such as `data-directory`.

### Categories

The category determines where a system page is in the menu. For the other types, it determines the group on their overview page. Choose it by what the player sees, not by the code: animations of a building belong to the buildings.

| Type of page | Categories |
| --- | --- |
| System, combat | `combat-targeting`, `weapons-projectiles`, `superweapons-special` |
| System, forces and economy | `units-movement`, `buildings-economy` |
| System, scenarios and AI | `ai-teams`, `maps-scenarios` |
| System, interface and technology | `interface-controls`, `rendering-presentation`, `audio-speech`, `multiplayer-networking`, `tools-diagnostics` |
| Setup & porting | `getting-started`, `configuration`, `compatibility-migration`, `troubleshooting` |
| Guide | `setup`, `configuration`, `files-formats`, `compatibility-migration`, `troubleshooting` |
| Internal | `architecture`, `simulation-systems`, `data-scripting`, `rendering-media`, `networking-persistence` |

Formats have a `kind` instead: `syntax`, `file`, `registry`, `record` or `binary`.

## Evidence

Only the code shows what the game does. [Facts](STYLE.md#facts) in the style guide explains how to check a page. Pay attention to these points:

- **Follow the code to the end.** Look at where a value is read, who calls this code, and where the value is first used. A key can be read and saved without doing anything.
- **Check if it can really happen.** The code still has parts of unfinished or removed features. If a reader can't get there, it doesn't belong in the manual. This includes everything about a map editor in the game. The same goes for statements about the original game: its code can ask which of several rules files to use, but the window for this isn't in `Game.exe` or `Language.dll`, so it never appears.
- **Debug builds:** code inside `#ifdef _DEBUG` only exists there. Say so on the page if this makes a difference. The site shows it automatically for hotkeys, fixed keys and command line options.
- **Frontmatter is part of the page.** Check the texts in the tables of enum, trigger and format pages as carefully as the rest.
- **Running the game** only shows what happened in this build and situation. Say how you tested it if you rely on it.

### Defaults

`when_omitted` says what happens if a key isn't set:

- For a fixed default, use `kind: value` and write the value as a modder would, such as `no` or `1.5`.
- If the default isn't fixed, use `computed`, `inherited` if it comes from another setting, or `context-dependent`, and explain it in `note`.
- Look at the default that the code passes when it reads the key, and check that nothing overwrites the value later. If the code passes the current value of the variable, find out which value that is. The initial value in the constructor is only right if the object is new, or reset, each time before the file is read.
- All rules are reset before they are read again, so a key that isn't in any rules file has its initial value. `[SpecialFlags]` is only read from the map, so write the value that it has when the map is loaded.
- If only some files are reset before they are read again, explain this once on the page about these files, not at each key.

`no_effect` is for a key that is read but doesn't do anything. It can still have a default.

### Source files

Enum, format, internal and Setup & porting pages have `source_files`, a list of the files that the page is based on. The paths start in the main folder of the repository, such as `code/init.cpp`, and the files must exist. When you mention code in a review or a handoff, give the name of the function or variable, because line numbers change. Don't mention code on pages for modders.

## Relationships and structured fields

Use `keys` on a system page and `uses_keys` in a guide for the keys that belong to it. For other links, use `see_also` on key pages and `related` on system, format, scripting, guide, internal and Setup & porting pages. The site adds the links in the other direction.

Don't write anything into the text that the site already shows from the frontmatter or the generated files, such as defaults, lists of keys, the fields of a format, or `no_effect`.

### Have the page read by someone who has not read the source

If you have just read the code, you can't tell what is missing on the page. Give new and rewritten pages to somebody who doesn't know the code. Let them read the finished page on the site, not the Markdown, and don't explain anything. Ask:

- What would you write into which file, to use this? If they can't answer, the page isn't finished.
- Which sentences did you have to read twice, and why?
- Which sentences or lines of the examples aren't needed?

If they miss something else, decide whether it belongs on this page.

## Lifecycle records

The change notes in `changes/` are called lifecycle records in the tools. Each one is for a version, and says which keys, actions, formats and so on it affects. [Change notes](PAGE-TYPES.md#change-notes) explains how to write the title and the text.

First look into the existing notes, `data/releases.yaml` and the Git history: was the thing that you changed already part of a release?

- **You added something, or changed something that was in a release:** add a note for the version in development.
- **You changed something that was added after the last release:** correct its existing note if it is no longer right. A fix for something that was never released doesn't need its own note.
- **Only the documentation or its tools changed:** no note.

Write one note for each change that people notice, not for each commit. Until the release, add later work on the same thing to it.

These fields are important:

- `targets` lists what is affected: `key`, `action`, `event`, `mission`, `format`, `enum`, `system` or `command`, with the effect `added`, `changed`, `deprecated` or `removed`. If the list is empty, link to the page in the text.
- `breaking: true` means that an existing mod, map or setup no longer works the same. Only these notes can have `migration`, a list of the steps that somebody has to do. Say who has to do it and what to change. Leave out general advice, such as "test your mod", and optional cleanup, such as deleting a setting that no longer does anything. If there is nothing to do, leave out the list.
- `credit` lists the author first, then everybody else who helped. It can't be empty.

If the number of a trigger action, event or team mission changes, this needs a note, because maps contain these numbers. If something is removed, [Public routes](MAINTAINING.md#public-routes) explains what else to do.

After a release, the version, category, `targets` and `breaking` of a note can't be changed. Mistakes in the title, the text and the migration steps can still be corrected. Notes that are in `main` can't be deleted or renamed. [Release checks](../docs/RELEASING.md#release-checks) has all the rules.

### Porting pages

Some changes make it necessary to edit a mod, a map or an installation that was made for another engine. Then change the page about it in the same commit:

| The files were made for | Page |
| --- | --- |
| The original game | [Porting a Tiberian Sun mod](content/using/porting-tiberian-sun-mods.md) |
| Vinifera | [Porting a Vinifera mod](content/using/porting-vinifera-mods.md) |
| Red Alert 2 or Yuri's Revenge | [Porting Red Alert 2 settings](content/using/porting-red-alert-2-settings.md) |
| Ares or Phobos | None yet. Create it with the first such change |

Add a row if a file needs a change to work the same in OpenTS, and remove it when this is no longer necessary. If it is decided that a feature of Vinifera won't be added, this needs a row too.

### Release candidates

While a version is a release candidate, its notes belong to its release branch, such as `release/0.3`:

- Add and correct its notes there. They get into `main` when the branch is merged. The check fails if the notes in `main` are different.
- A change that is only in `main` gets a note for the next version, even if it changes something that is new in the candidate.

If a fix for the candidate doesn't change any note, write a short message for the testers on the release branch:

```powershell
python manual/tools/manage.py scaffold change <id> --rc --title "<title>" --credit <author>
```

This creates `changes/rc/<id>.md`. The message has a title, such as "Fix the sidebar flicker after loading a save", but no text, and is only shown in the GitHub release notes of the next candidate.

## Handoff

Say which commands you ran, with the results, and what you didn't check. Only commit, push or publish if you were asked to.
