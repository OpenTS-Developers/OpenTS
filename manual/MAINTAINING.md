# Maintaining the manual system

Read this before you change the tools of the manual, its generated data or the addresses of its pages. To write or change a page, read [Authoring](AUTHORING.md). To publish a new version of OpenTS, read [Releasing](../docs/RELEASING.md).

Paths without another folder in front are inside `manual/`.

## Which file decides what

| Subject | File |
| --- | --- |
| Versions of Python and its packages | `tools/.python-version`, `tools/requirements.txt` |
| Versions of Node.js, npm and the site's packages | `site/.nvmrc`, `site/package.json`, `site/package-lock.json` |
| INI keys, scripting and commands | The source code of the engine, read by `tools/manage.py` |
| Fields and values that are allowed in data and frontmatter | The JSON schemas in `schema/` |
| Versions of OpenTS | `data/releases.yaml` |
| Change notes | `changes/` |
| Removed keys, actions, commands and so on | `data/tombstones.yaml` |
| Addresses with the numbers of trigger actions, events and team missions | `data/scripting-route-aliases.yaml` |
| Fixed keys and command line options | `data/command-adapters.yaml` |
| INI keys that need a decision by hand | `data/adjudications.yaml`, `data/ini-read-exclusions.yaml` |

Both the Python tools and the site use the schemas. If you change one, update both and their tests. Never change a schema, a tool or one of these files only to get rid of an error.

## Generation and validation

`update` creates the three generated files with `extract.py`, `scripting.py` and `commands.py`. If one of them fails, none of the files is changed. `check` does the same in a temporary folder and fails if the files in the repository are different.

### INI keys

Every place in the code that reads an INI key has to be in `data/ini-keys.yaml`, or excluded with a reason in `data/ini-read-exclusions.yaml`. Only exclude something that isn't a setting for modders. If the file, section or type of a key is wrong, correct the extractor or add an entry to `data/adjudications.yaml`.

- The name of a key is everything to the left of `=`, even if it is a number. In the code, the name is always the argument after the section. `extract.py`, the scanner that looks for missing keys, and `tools/extraction_history.py` rely on this, so change them together.
- The generated files name the class and the variable that a key is stored in, but no line numbers. Moving code within a file therefore doesn't change them.
- A key can have several meanings, called scopes. If several classes read a key in the same way, it gets one scope, for the class that covers the most types. The order in which the classes are read doesn't matter, and `tools/tests/test_scope_coalescing.py` checks this.
- If the engine reads the same entry twice for the same purpose, list the second one under `absorbs` in `data/adjudications.yaml`. If a released change note uses the scope that disappears because of this, add both to `MERGED_KEY_SCOPES` in `tools/versioning.py`, because the note can't be changed.
- On the site, always get the scopes of a key from `allKeys`. Otherwise a table can show the default of the wrong scope. If a section has the same key more than once, `label:` on its page tells them apart. If one scope of a key does nothing, leave it out of the tables, but not the others.

### Commands

`commands.py` finds the hotkeys in `AllCommands`. It finds the command line options in `Parse_Command_Line`, and in the rows of the `SWITCHES` table in `code/launch/launcher.cpp` whose `StartsLaunch` is true. Every fixed key and every command line option that it finds in the code needs an entry in `data/command-adapters.yaml`, or an exclusion with a reason. The IDs of commands are case-sensitive. Don't guess the default key of a command from its declaration.

If all the code that reads an option is inside `#ifdef _DEBUG`, its `group` must be `debug-build` and its `availability` only `debug`. No other option may have either. Otherwise `update` fails. The title, description, audience and group of an entry are text for the manual, so changing them needs no change note.

### Enums and formats

Not every enum of the engine is in the manual. An enum page needs an entry in `ADAPTERS` in `tools/enum_drift_engine.py`, which names the enum in the source code and has the same constants, numbers, names and order. Documenting an existing enum isn't a change of the engine.

The fields of a format are written by hand in its frontmatter. Its address is `/formats/<file name>/`, except for these four, which have to keep their old ones:

- `/mapping/team-types/`
- `/mapping/task-forces/`
- `/mapping/scripts/`
- `/mapping/ai-triggers/`

### Changes that need a note

The check compares the generated files and the enums with an older commit: the last one, or the one that you choose with `--base-ref`. It fails if there is no change note about one of these changes:

- a key, a scope of a key, a command, a trigger action, event or team mission was added or removed
- the number of a trigger action, event or team mission changed
- an enum or a command changed
- a format page was removed

The check doesn't notice other changes, such as a new default or a different behavior. If the extractor had only missed a key that the engine already read before, it needs no note.

For something that is new in an unreleased version, its existing `added` note is enough, even if you change it later. This works for commands, enums and the numbers of trigger actions, events and team missions, if:

- the note was already there in the older commit, for the same thing and the same scope
- its version is the one in development, or a release candidate whose branch is being merged

Things that were already in the engine when the change notes started have no `added` note, so a change to them needs a note with the effect `changed`.

### Tests

The full check runs `astro check` while it builds the site, because the build creates the types that it needs. For this, it sets `MANUAL_CHECK_TYPES=1`. `check --skip-build` runs it separately.

The plugin [`markdownBaseLinks`](site/src/lib/markdown-base-links.mjs) adds the base path of the site to links that start with `/`. If you change it, test the site with and without a base path.

`check --skip-build --incremental` skips tests that have already passed with the same files. It stores only hashes of these files, in `.cache/manual/` in the main folder of the repository:

| Test | Runs again if one of these changed |
| --- | --- |
| Release tests | Tools and tests of the manual, schemas, Python and its packages, Git |
| Extractor tests | The same, the source code of the engine and `data/` |
| Types of the site | The site, its settings, the schemas, the generated types, Node.js and the installed packages |

If a test needs another file, add it in `tools/check_cache.py`. If you edited an installed package, run the check without `--incremental`.

## Public routes

The address of a page must never stop working. If you move, merge or remove a page, its old address needs a redirect, an alias or an entry in `data/tombstones.yaml`, and a test in the checks of the finished site. Changing a title must not change the address. Before you finish, compare the list of all addresses with the one from before.

If you remove a key, action, command or something else that has a page, it needs a change note with the effect `removed` and an entry in `data/tombstones.yaml`. Its old address then shows a page that says so. This page isn't in the menu or the lists, but the search finds it. The entry takes the version from the change note, so don't write it there.

- **Trigger actions, events and team missions:** the addresses with their numbers are in `data/scripting-route-aliases.yaml`. Add the number of each new one there. Maps contain these numbers, so never give one to something else. If the C++ name of a trigger event changes, add it to `EVENT_MANUAL_IDS` in `tools/scripting_engine.py`, so that the address stays the same.
- **Command line options:** `/using/command-line/<name>/` leads to the entry on the page with all options. If an option is removed, its tombstone uses this address.
- **Merged system pages:** add the old and the new ID to `MERGED_SYSTEMS` in `tools/versioning.py` and in `site/src/lib/data.ts`. The old address then leads to the new page, and old change notes can still use the old ID.
- **Other INI files:** `[General]` of the music has `/reference/other/general/`, and that of the sound effects has `/reference/other/sound-general/`. If two more sections would get the same address, set `literalSlugs` for the new one in `OTHER_INI_FILES` in `site/src/lib/reference.mjs`.

## Search

`site/src/components/Search.astro` is the search of the site. It first shows pages whose names match, then pages with the words in their text.

- The names come from `dist/search-names.json`, which the build creates. Exact names are first, then names that start with the search text. Among equally good results, system pages, guides and Setup & porting pages come before settings.
- A change note is only shown by name if its whole title was entered or the filter "Changes" is on. In the text results, change notes are last.
- Words such as "how do I" are ignored. If fewer than 20 pages have all other words, up to 20 pages with at least two of them are added, or with one if there are none with two.
- Pagefind searches the text. Mark lists of other pages with `data-pagefind-ignore`. Otherwise a list can be shown before the page that it links to.

`check:search` checks that each page is the first result for its own title. If you improve the results for a certain search, add it there. The search only works in the finished site, so run `npm run build` and `npm run preview`.

## Publication

These environment variables set up the build:

| Variable | Meaning |
| --- | --- |
| `DOCS_SITE` | Address of the server, without a path |
| `DOCS_BASE` | Path of the site on this server |
| `DOCS_REPOSITORY_URL` | Repository for links to the source and for feedback |
| `DOCS_REVISION` | Commit for these links |
| `DOCS_DEMO` | `1` marks the build as a demo |

The workflow takes the address and the repository from GitHub, so it also works in a fork. A demo, or a build with the path `/Docs-Demo`, doesn't have the link to the community.

`DOCS_REVISION` is shown on every page but isn't part of the search. Pagefind would split it into short pieces such as `6`, which every page would then contain, and the results would get worse. Keep other values that are different in each build out of the search in the same way.

The site from `manage.py check` also has three test pages, for a removed key, system and command. They must not be published. The workflow therefore builds the site a second time without them and checks that they aren't there. Another test checks `MANUAL_TEST_FIXTURES`, the variable that turns them on. Keep both.

## Maintainer validation

- Tests shouldn't have to change when a page is added. Take what they expect from `content/`, `data/` and `site/src/i18n/en.mjs`. Write it by hand only for a decision, such as an address that has to stay, a stored number, a fixed key or the order of the menu. Never test for a certain number of entries.
- Run the tests for your change first, and `python manual/tools/manage.py check` at the end.
- If you change the look of the site, open it with `serve`, in a wide and a narrow window.
- If you only change guides such as this one, run `npm run check:docs` in `manual/site`, which checks the links, and make sure that the pages, the generated data and the addresses are still the same.
- Report the results and what you didn't check.
