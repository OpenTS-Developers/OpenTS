---
name: sync-opents-manual
description: 'Use when the current OpenTS branch, worktree, or a named range of commits contains engine changes and the manual under manual/ must be brought up to date. Derives the documentation scope from the diff instead of a fixed checklist, updates the owning pages, key scopes, lifecycle records, and catalog contracts, and verifies with the manual tooling.'
---

# Sync the OpenTS manual with engine changes

The diff defines the work. Establish what changed before reading or editing any page, and update only what those changes affect.

Paths in this skill are relative to the repository root.

## 1. Read the binding instructions

- `AGENTS.md`, `CONTRIBUTING.md`, and `docs/STYLE.md`.
- `manual/AGENTS.md`, `manual/README.md`, `manual/AUTHORING.md`, `manual/STYLE.md`, and `manual/MAINTAINING.md`.
- Read `docs/BUILDING.md` before making or repeating a build claim.

This skill orders the work. `manual/AUTHORING.md` owns the authoring rules, and `manual/STYLE.md` the wording of pages and records; where this skill differs, follow them and say so in the handoff. Many pages are older than the style guide, so don't copy their wording.

## 2. Agree who runs the manual tooling

`manage.py update` regenerates the catalogs, `check` runs the full local suite, which takes over a minute, and `serve` runs `update` before it starts the site. Before running any of them, ask the user one question: will they run the tooling themselves, or should you? Record the answer and follow it in steps 5, 10, and for `serve`.

- If you run them, run `update` in step 5 and `check` in step 10.
- If the user runs them, give them the exact command with its `--base-ref`, ask them to run `update` before you read the catalog delta, and to run `check` and report its result before the handoff. Do not run any of the three yourself.
- If nobody can answer, such as in a non-interactive run, run them yourself and say so in the handoff.

In a fresh worktree, run `python manual/tools/manage.py doctor` first, or have the user run it, and install what it reports missing as `manual/README.md` under "Setup" describes.

## 3. Establish the change set every run

Never assume the change set. Confirm the worktree and inspect it:

```powershell
git rev-parse --show-toplevel
git status --short
git branch -vv
git log --oneline --decorate -10
```

Pick the base, then resolve it to a commit hash with `git rev-parse <base>` so later commands use the same point:

- On a topic branch, use `git merge-base HEAD origin/main`. Do not use the branch's own upstream: a pushed topic branch tracks its own remote copy, and that diff is empty. Use `upstream/main` in place of `origin/main` when that remote exists and the branch was cut from it.
- On `main`, the engine changes may already be pushed. Ask the user which commits to cover, such as a commit range or "since tag X", unless they already named one.
- When the user names a base or range, use it.

List and read the changes, with `<base>` as the hash:

```powershell
git diff --stat <base>...HEAD
git diff <base>...HEAD -- code/ ui/
git diff --stat HEAD
git diff HEAD
git ls-files --others --exclude-standard
```

Include uncommitted, staged, and untracked work. A change set may contain several related additions, fixes, and intermediate documentation commits; review all of them, and check whether an existing change record already covers part of the work. Treat manual pages and records the change set already touched as drafts to verify, not as settled text.

Classify each behavior change as preserved, fixed, or intentionally changed, and trace it in the source:

- Find the concrete reader, caller, initialization order, and first consequential use.
- When a shared helper replaces direct member access, follow **every** call site. The helper can add behavior the feature name does not mention, such as extra multipliers, fallbacks, or cached state. If the reach beyond the stated feature is unclear or contradicts existing documentation, ask the user whether to document it as intended or narrow the code first.
- Check boundaries: omission, zero, negative, fractional, rounding, clamping, and type variants where they differ.

## 4. Note the release state

Read `manual/data/releases.yaml`. Note the `development` version, which new records target, and any `candidate` version. While a version is a candidate, its release branch owns its records; see "Release candidates" in `manual/AUTHORING.md`. A change made only on `main` takes a development record, even when it changes an entity the candidate added.

## 5. Inventory the generated entities

Run `update`, or have the user run it, as agreed in step 2:

```powershell
python manual/tools/manage.py update --base-ref <base>
```

Without `--base-ref`, `update` and `check` compare against `HEAD`. On `main` with the engine commits already in, that delta is empty and missing omission metadata or records pass unnoticed.

`update` writes the catalogs first and then validates. A nonzero exit after the catalogs are written usually lists authoring work this skill is about to do, such as a missing page or omission field; read the messages and continue. If extraction itself fails, such as an INI read or command the extractor does not recognize, stop and ask the user. Extractor adapters, exclusions, and aliases are contracts; do not edit them to make `update` pass.

Then inspect the committed and uncommitted catalog deltas:

```powershell
git diff <base>...HEAD -- manual/data
git diff HEAD -- manual/data
```

New or changed keys, key scopes, commands, trigger actions, events, and missions need authored pages and lifecycle targets. Never edit `manual/data/ini-keys.yaml`, `manual/data/scripting.yaml`, or `manual/data/commands.yaml` by hand. `commands.yaml` and `scripting.yaml` may show as modified only by line endings; confirm with `git diff` before reporting a catalog change.

A key whose spelling is now read by readers with different backing members gains multiple scopes, which the catalog marks `needs_review` until `manual/data/adjudications.yaml` records a verdict. The header of that file gives the format. List every scope of the flagged key, keyed by its `DeclaringClass::member` identity, and choose for each: `distinct` for a separate setting that shares the name, `absorbs` for reads of the same setting, or `specializes` for a narrower meaning that replaces a broader scope. Then run `update` again, or ask the user to. If you cannot tell whether two readers mean the same setting, ask the user.

## 6. Choose the page owner

Use the table in `manual/AUTHORING.md` under "Choose the fact owner". In practice:

- A new or changed INI assignment owns a key page: parsing, accepted values, omission, and one statement of its effect.
- A formula, ordering, limit, or interaction owns the system page. Do not copy the calculation into a key page or the values into a system page.
- A new script or command entity owns its generated-page route. A command line option's one-sentence description lives in `manual/data/command-adapters.yaml`; longer text goes in its overlay page.
- Visible engine additions and behavior changes own a record under `manual/changes/`.
- A change that ports or changes a Vinifera feature also updates `manual/content/using/porting-vinifera-mods.md`. One that follows Red Alert 2 or Yuri's Revenge updates `manual/content/using/porting-red-alert-2-settings.md`.
- Architecture and ownership notes belong under `manual/content/internals/`.

Start each new page with `python manual/tools/manage.py scaffold`; see `scaffold --help` for the page types. Search the target folder first, because scaffold refuses to overwrite an existing page. Replace every `TODO:`. A multi-scope key's hub page cannot be scaffolded; write it by hand (step 7).

## 7. Key pages, scopes, and omission

- Keep an existing key's page layout. Some single-scope keys have only a `<route>--<scope>.md` page; adding an unscoped page with `when_omitted` beside it fails as a duplicate omission claim.
- A new single-scope key uses the page that `scaffold key` creates, with `when_omitted` on that page.
- A multi-scope key keeps an unscoped hub page with `key` and `summary` and no `when_omitted`, plus one `<route>--<scope>.md` page per scope with `scope:`, `label:`, and its own `when_omitted`. Scaffold each scope page with `--scope`. A hub body is optional and renders after the scope sections.
- The hub summary renders in reference tables for every scope, so it must describe the key as a whole. A scope label becomes that scope's section heading and its row label in multi-reading tables.
- `when_omitted` on the hub page of a multi-scope key is invalid. Validation requires omission metadata for every scope of an added or behavior-changed key, and names the missing scope.
- Take scope ids from the catalog or from the scaffold error, which lists them. An id is usually the slug of the first `applies_to` entry, but takes a numeric suffix on a collision and falls back to the section when `applies_to` is empty. Scope anchors are `/keys/<route>/#scope-<scope>`.
- When an existing key gains a second meaning, split its page and rewrite the hub summary. Keep the established `/keys/<route>/` URL as the hub.
- A new key is an addition target; a new scope of an existing key is an addition target that names that scope.

## 8. Update every page that states the old behavior

Link facts to their owner; do not copy rendered fields such as file, section, applicability, accepted values, omission, or command metadata into prose.

Search all public content for the old claim, not only the owning page:

```powershell
rg -n "old term|old key|old limit" manual/content manual/changes manual/data/command-adapters.yaml
```

Use the grep tool when `rg` is not installed. Follow links in both directions. A key page, a system page, and a change record may all need to change for one behavior. Remove or narrow claims that the new source contradicts, including claims about cached state, defaults, or type variants in adjacent pages.

## 9. Lifecycle records

Follow "Lifecycle records" in `manual/AUTHORING.md`, which owns these rules. Check the existing records and Git history first, and establish whether the affected behavior shipped in a released version.

- Do not add a record for documentation-only work, prose edits, source-location fixes, extraction corrections, or catalog migrations.
- A fix or adjustment to an unreleased addition needs no record of its own. Amend the addition's record if its description no longer matches; keep its release, and add targets for any new entities it now covers.
- A new engine entity or a change to released behavior needs a record targeting the development version from step 4. Do not add or edit a candidate's record on `main`.
- Target every entity the reader reaches: added keys with their scope, a system whose behavior changed, and any other changed owner. Use `breaking: true` only for a real compatibility break, with ordered `migration` steps only when users have a concrete upgrade action.
- A removed engine entity needs a tombstone at its established route. Removing one scope of an active key needs a scoped removal target and no tombstone. Moving a page needs a redirect or alias. Never change a route as part of prose work.
- Every record needs a non-empty `credit` list with the author first. Ask the user who to credit if the commits do not make it clear.
- Write the title and the text as "Change notes" in `manual/STYLE.md` describes.

## 10. Verify before handoff

Run `check`, or wait for the user's result, as agreed in step 2:

```powershell
python manual/tools/manage.py check --base-ref <base>
```

- `check` regenerates the catalogs and compares them with the tracked files, so a stale tracked catalog fails as drift. Run `update` first, or ask the user to, when adjudications or engine changes since step 5 may have changed the catalogs.
- If `check` fails, fix the cause and run it again, or ask the user to. Do not hand off with a failing `check` unless the failure is unrelated to this work and you say so.
- For presentation changes, use `serve --base-ref <base>`, or ask the user to, and inspect representative desktop and narrow layouts.
- Have each new or substantially changed page read by someone who has not read the source, as "Have the page read by someone who has not read the source" in `manual/AUTHORING.md` describes, or list it in the handoff as not done.
- Inspect the final diff for generated churn, route changes, temporary files, and out-of-scope edits. Keep unrelated dirty-worktree changes intact.

## 11. Handoff

Report:

- the worktree, branch, base hash or range, and the change set reviewed;
- each behavior and the manual pages that now own it;
- the generated-catalog delta, or that it is empty;
- the exact commands run, who ran them, and their results;
- the checks not run and why.

Commit or push only when the user explicitly asks. Leave pull requests, issues, and other messages to maintainers to the human, as `AGENTS.md` requires.

## Traps

- A confined shell, such as the Codex sandbox, may be denied reads of freshly written generated files while the file-reading tools still work. Use the file tools, or `git show HEAD:<path>` for the committed copy, and report the access problem only if it blocks the work.
- Do not infer the base from a branch name or its upstream. Confirm the merge base or range and read the diff.
- On `main`, an empty upstream diff does not mean there is nothing to document.
- A state change or helper substitution can affect callers that never mention the feature. Trace them.
- A key that gains a scope changes the omission and scaffold contract even though its spelling did not change.
- An existing route that now needs a split must remain reachable. Never change a route to fix prose.
