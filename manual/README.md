# OpenTS manual source

The [OpenTS manual](https://opents-developers.github.io/OpenTS/) is for players, modders and people who work on the engine. The site is built with Astro and Starlight. Some of its data, such as the lists of INI keys, is read from the source code of the engine. The pages themselves are written by hand.

## Guides

- [Authoring](AUTHORING.md): which page a fact belongs to, how to check it, change notes, and the steps from start to finish
- [Style](STYLE.md): how to write pages and change notes
- [Word bank](WORDS.md): the words that modders use
- [Page types](PAGE-TYPES.md): additional rules for each type of page
- [Maintaining](MAINTAINING.md): the generated data, addresses, search and publishing
- [Agent instructions](AGENTS.md): additional rules for AI agents

## Folders

| Folder | Contents |
| --- | --- |
| `content/` | The pages |
| `changes/` | The change notes |
| `data/` | Generated lists, and lists that are maintained by hand |
| `schema/` | JSON schemas for the data and the frontmatter of the pages |
| `tools/` | Python tools for generating and checking, and a pre-push hook |
| `site/` | The Astro site and its tests |

## Setup

You need Python and Node.js in the versions from `tools/.python-version` and `site/.nvmrc`, and npm in the version from `packageManager` in `site/package.json`. Run all commands in the main folder of the repository:

```powershell
python -m pip install -r manual/tools/requirements.txt
npm ci --prefix manual/site
python manual/tools/manage.py doctor
```

`doctor` checks if everything is installed in the right version. `doctor --verbose` shows which programs it found.

## Commands

Every command starts with `python manual/tools/manage.py`:

| Command | What it does |
| --- | --- |
| `update` | Reads the source code again and updates `data/ini-keys.yaml`, `data/scripting.yaml` and `data/commands.yaml`. Then it shows what changed in the engine and checks the pages |
| `serve` | Does the same as `update`. If there are no errors, it starts the site on your computer |
| `check` | Checks everything: the generated files, the pages, the change notes, the tests, and a complete build of the site. It doesn't change any files that are in Git |
| `check --skip-build` | The same without building the site. It doesn't find links to missing pages or pages that can't be built |
| `scaffold` | Creates a new page or change note. It never overwrites a file, and the checks fail until you have replaced each `TODO:` |
| `release-notes` | Shows the change notes of a release as Markdown, see [Releasing](../docs/RELEASING.md#release-notes) |

Use `update` while you work, `serve` to look at the result, and `check` at the end. To see the options of a command, add `--help`.

`update`, `serve` and `check` compare the engine with the last commit, so they don't notice changes that you have already committed. To compare with the commit where your branch started, use this in PowerShell:

```powershell
python manual/tools/manage.py check --base-ref (git merge-base HEAD origin/main)
```

The site from `check` contains three test pages. To build one that can be published, run `npm run build` in `manual/site`.

## Pre-push hook

This hook checks the manual before each push that could break it. To turn it on, enter this command:

```powershell
git config core.hooksPath manual/tools/hooks
```

Git then ignores the hooks in `.git/hooks`. If you have some there, copy `manual/tools/hooks/pre-push` into that folder instead.

The hook runs `check --skip-build --incremental` on your working folder, including changes that you haven't committed. It compares with the last commit that was pushed to this branch or, for a new branch, with the commit where it left the default branch. If Git doesn't know that branch, it compares with the last commit. `--incremental` skips tests that have already passed with the same files, and shows them as `REUSED`. The pages are always checked. To push without the hook, use `git push --no-verify`.
