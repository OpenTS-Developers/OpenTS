---
name: sync-opents-manual
description: 'Use after any OpenTS change under code/ or ui/ that a player, modder, mapper or client author can notice, even without a new setting: a fix, a default or limit, a hotkey, a command line option, a trigger, a file format, a screen, or something removed. Also use it to bring the manual up to date with a branch or a range of commits. Finds every manual page that the change makes wrong or incomplete, updates the pages, change records and catalogs, and runs the manual check.'
---

# Sync the OpenTS manual with engine changes

After this, every page that the engine changes affect is correct and complete, and nothing else has changed. Start from the diff, not from the pages.

Paths are relative to the repository root. The searches use `rg`; use your own search tool if it isn't installed.

## 1. Read the rules

- `AGENTS.md`, `manual/AGENTS.md`, `manual/README.md` and `manual/AUTHORING.md`.
- `manual/STYLE.md`, the section for your type of page in `manual/PAGE-TYPES.md`, and in `manual/WORDS.md` the parts "All pages", "Grammar" and those for your topic.
- `manual/MAINTAINING.md` if you remove something, or change a command line option, a fixed key, a schema, a route or the tooling.

If this skill conflicts with these guides, follow the guides and mention the conflict in the handoff. The manual describes the code, so pages are never evidence: check every statement in the source.

In a fresh worktree, run `python manual/tools/manage.py doctor`, and install what is missing as "Setup" in `manual/README.md` describes. A newer Node.js of the same major version is fine if `check` works.

## 2. List what changed

Find the base and turn it into a hash with `git rev-parse`:

- On a topic branch, it is `git merge-base HEAD origin/main`, or `upstream/main` in a fork that has it. Don't use the branch's own upstream, because a branch you've just pushed is identical to its upstream.
- If the user names commits or a range, use those. The base of a single commit is its parent. Leave out uncommitted changes unless they are part of the work the user asked you to cover. On `main`, ask which commits to cover if the user hasn't said it.

```powershell
git status --short
git diff --stat <base> <end>
git diff <base> <end> -- . ":(exclude)manual"
git diff HEAD
git ls-files --others --exclude-standard
```

`<end>` is normally `HEAD`. If it is an older commit, check that later commits haven't changed the behavior again: the pages describe the current code. Open the untracked files too. Manual pages and records that are already part of the changes are drafts to check.

**Make a list of everything that a player, modder, mapper or client author could notice.** Go through the diff file by file. Commit messages often leave out side effects. Each line says what happened before, what happens now, and when. Include removed things, defaults and limits, files that the game reads or writes, hotkeys, texts on the screen, and fixes. Sum up the rest in one line, such as "refactoring, no visible effect".

Check each line in the source:

- **Follow every caller and reader of a function, value, message or condition that changed,** including those outside the diff. In a past change to the queue at hospitals, this led to the Stop command, repair depots and buildings that are switched off.
- **Follow the consequences too,** up to what the player sees. If something is destroyed, sold or stopped in a different way, that can change experience, score, survivors, sounds, visibility and trigger events.
- Compare what each changed condition did before and does now, including an order that is given twice or interrupted.
- Try the limits: no value, `0`, negative numbers, fractions, very high values, other types of units and buildings.
- If a change reaches further than it seems to be meant to, ask the user whether that is intended before you describe it.

If the changes touch what is saved or calculated in a match, the skill `save-serial-lockfile` applies too. Use it, or say in the handoff that it is still to do.

## 3. Update the catalogs

```powershell
python manual/tools/manage.py update --base-ref <base>
git diff <base> -- manual/data
```

Without `--base-ref`, both `update` and `check` compare with `HEAD` and miss what is already committed.

`update` writes the three catalogs `ini-keys.yaml`, `scripting.yaml` and `commands.yaml` in `manual/data/`. Never edit them by hand. It ends with an error if pages or records are still missing, which is normal at this point. Each new key, command, trigger action, event and team mission needs a page and a record.

- **New command line option or fixed key:** `update` fails until it has an entry in `manual/data/command-adapters.yaml`. Copy a similar entry and change it. "Generation and validation" in `manual/MAINTAINING.md` has the rules.
- **`needs_review`:** a key is now read in places that may mean different things. Enter a decision in `manual/data/adjudications.yaml`, as described at the top of that file, and run `update` again. If you can't tell whether they mean the same, ask the user.
- **Any other failure,** such as an INI read that it doesn't recognize: ask the user. Don't add an exclusion or change an existing entry only to make `update` pass.

## 4. Find every affected page

The page of the changed setting is rarely the only one. Do this for each change on your list, and note the pages that you find:

1. **Settings.** Collect the keys that the changed code uses, from the diff and from `manual/data/ini-keys.yaml`, where `declared_in` and `member` name the C++ class and member that most keys fill. Some keys are first read into a local variable, so search for the name of the key as well. Include the settings that decided the result before the change, and those that assign the thing that changed, such as `Primary` for a weapon. Then find the pages that name them. Read the system pages and the pages of these keys completely, and look at the matching lines of the others before you rule them out:

   ```powershell
   rg -l -w "KeyOne|KeyTwo" manual/content manual/changes manual/site/src/content/docs
   ```

   If this finds nothing for a key that has a page, the command is wrong.
2. **Hotkeys, triggers and team missions.** If one of them runs the changed code, follow the callers up to its class or constant. Look it up: in `commands.yaml`, `route_id` of the entry with this `class` is the name of the file in `commands/`. In `scripting.yaml`, `index` of the entry with this `id` is the name of the file in `scripting/actions/`, `events/` or `missions/`.
3. **Words.** An outdated sentence often names no setting. Search for what the reader would see. For weapons that can now be fired while cloaked:

   ```powershell
   rg -n -i "uncloak|surface|submerged" manual/content manual/changes manual/site/src/content/docs manual/data/command-adapters.yaml
   ```

4. **Lists that are now incomplete.** A change often adds something to a group that already exists: what stops without power, who can enter, what the Stop command cancels. The code next to the change usually shows the other members. Search for them, such as "laser fence" when sensors now need power too, and check each list, table, "all", "only" and "never" that you find.
5. **Files.** Pages in `formats/`, `enums/`, `using/` and `internals/` name their source files: `rg -l "code/<file>" manual/content`. The other pages don't.
6. **Links.** Search for links to the pages that you found, such as `/keys/primary/`. The sentence around a link may no longer be true.
7. **Areas without settings:**

   | Change | Look at |
   | --- | --- |
   | Launch files, results, statistics | `formats/launch-request.md`, `formats/spawn-ini.md`, `formats/stats-dmp.md` |
   | Network, saved games, out-of-sync errors | `systems/network-*.md`, `formats/save-games.md`, `using/compatibility-and-saves.md`, `using/out-of-sync-reports.md` |
   | Options in `sun.ini` or `opents.ini` | `systems/game-options.md`, `formats/opents-ini.md` |
   | Files in `ui/`, or the data that the game gives them | `systems/ui-files.md`, and the page about what the screen shows |
   | Debug commands and logs | `systems/developer-mode.md`, `using/debug-logging.md` |

8. **Mods and maps that need an edit.** If the original game, Vinifera or Red Alert 2 has the same feature, compare how it works there, even if the setting has the same name. Look it up in the documentation or source of that engine. If a file made for it needs an edit to work the same way, add that to `porting-tiberian-sun-mods.md`, `porting-vinifera-mods.md` or `porting-red-alert-2-settings.md` in `manual/content/using/`, and delete advice that is no longer needed. "Lifecycle records" in `manual/AUTHORING.md` has the rules, including those for Ares and Phobos. If you can't, say so in the handoff, and don't guess.
9. **Outside the manual:** `README.md`, `CONTRIBUTING.md` and `docs/`.

## 5. Write

On each page that you found:

- Correct what is wrong now, in the text and in summaries, defaults, tables, INI blocks and warnings. If a fix makes advice unnecessary, delete the advice.
- Add what is new, if "What to keep" in `manual/STYLE.md` lets it in. Otherwise the change record is enough.
- Leave everything else alone.

"Choose the fact owner" in `manual/AUTHORING.md` says where a fact belongs. Write it once and link to it.

**A new key** gets a page and a place in a topic:

1. Create the page with `python manual/tools/manage.py scaffold key <Key>`. Use this form even if `update` suggests `--scope`, unless the key has several meanings (step 6).
2. Find the system page with the settings that are used together with it. If the key has an effect, add it to `keys:` there and to the INI block of the section where a modder would set it. If the section has no block, add one. Only start a new topic if none fits.
3. Name this section on the page of the key. The site then shows it there, so don't repeat it:

   ```yaml
   ---
   key: LeadershipRating
   summary: The unit with the highest rating leads its team and chooses the targets.
   section: ai-team-production#choosing-targets
   when_omitted:
     kind: value
     value: "5"
   ---
   ```

4. Below that, only write what concerns this key alone. Many keys need no text. Delete every `TODO:`.

`scaffold --help` lists the other types of pages. The description of a command line option is in `manual/data/command-adapters.yaml`.

These mistakes are the most common:

- The text explains more than a reader needs to set the key.
- It gives values or units of the original rules as if they were part of the engine.
- It explains how the code works, or mentions a bug where "What to keep" doesn't allow it. Bugs go into the handoff.
- A sentence broke when it was shortened.

## 6. Keys with several meanings

Skip this step unless a key has, or now gets, more than one scope. One scope can cover several types and is named after the first.

- The key has a main page with `key` and `summary` only, and one page `<route>--<scope>.md` for each scope, with `scope`, `label`, `summary` and `when_omitted`. Create these with `scaffold key <Key> --scope <scope>`, and write the main page by hand. The names of the scopes are in the catalog.
- If a key gets a second meaning, split its page this way and rewrite the `summary` of the main page so that it covers both. The address `/keys/<route>/` stays the same.
- Some keys with one scope only have a page with `--<scope>` in its name. Leave them like that.

## 7. Change records

"Lifecycle records" in `manual/AUTHORING.md` has the rules, and "Change notes" in `manual/PAGE-TYPES.md` says how to write one. `manual/data/releases.yaml` has the version in development, and the one that is a release candidate, if any. See "Release candidates" in `manual/AUTHORING.md` for that case.

- **Something new, or a change to something that was in a release,** needs a record for the version in development. Look for an existing one first.
- **A change to something that hasn't been released yet** needs no record. Correct the one that announced it.
- **Documentation alone** needs none.
- **Targets:** everything that changed and is a key, command, action, event, mission, format, enum or system. A new key is a target without `scope`. Name the `scope` when an existing key gets or loses a meaning.
- **`breaking: true`** if a mod, map, saved setting or client stops working as before, with `migration` steps if somebody can do something about it. If a step is for mods or maps, the porting page from step 4 needs the same advice.
- **Something removed:** see "Public routes" in `manual/MAINTAINING.md`. Delete the page, add an entry to `manual/data/tombstones.yaml`, and give the record the effect `removed`. Then take the name out of all `keys:` lists, INI blocks and links. If a key only loses one of its meanings, it needs no entry there.
- **`credit`:** the author first. Ask the user if the commits don't show who it was.
- **File name:** what changes for the reader, such as `weapons-fire-while-cloaked`.

## 8. Check

```powershell
python manual/tools/manage.py check --base-ref <base>
```

This takes about a minute. Fix what it reports and run it again. It can't tell whether the text is right or a page is missing, and it doesn't notice links to a heading that doesn't exist. So also do this:

- Go through your list from step 2 once more. Each line needs its pages and its record, or a reason why not.
- Read the whole section around each sentence that you changed. The text next to it may now say the opposite.
- If you renamed a heading, search for links to it.
- Have new and largely rewritten pages read by somebody who hasn't seen the code, as `manual/AUTHORING.md` describes. If nobody is available, say so in the handoff.
- Look through the final diff for changes that don't belong there.

## 9. Handoff

Report:

- the base, and the commits and files that you covered;
- your list, with the pages and the record for each change, or the reason why it needs none;
- what you couldn't check or weren't sure about, such as how another engine does it;
- bugs in the engine, and things that the change forgot, with file and function;
- the commands that you ran and their results;
- if there is no new or changed record: that the pull request needs the label `no change record`.

Only commit or push if the user asks for it. Pull requests, issues and messages to maintainers are written by people, as `AGENTS.md` says.

A sandbox, such as the one Codex uses, can prevent `update` and `check` from writing or reading their files. If this isn't a problem with the manual itself, run what works, such as `check --skip-build`, and report the rest as not done.
