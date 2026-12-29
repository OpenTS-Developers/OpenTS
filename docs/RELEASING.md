# Releasing OpenTS

A minor version, such as 0.3.0, is finished on its own branch, `release/0.3`. It usually has one or more release candidates before the final version. Publishing a release on GitHub starts the workflow that builds it and adds the files.

The examples below use 0.3.0 as the version to release and 0.4.0 as the next one.

## Publish the first candidate

1. Choose a commit in `main` that has everything for the release. `main` can't have another [candidate](#release-registry) at this time.
2. Create the branch `release/0.3` and the tag `v0.3.0-rc1` there. Push both.
3. Publish a release from this tag on GitHub with "Set as a pre-release". Tell the testers to use the same build when they play together or exchange saves, because the game [can't always tell](#saves-and-network-games) builds of the same version apart.
4. In `main`, set 0.3.0 to `candidate` in `manual/data/releases.yaml`, add 0.4.0 as `development`, set it in `CMakeLists.txt`, and set `GameVersionSerial` in `code/saveload.cpp` to 0. Run `python manual/tools/manage.py check`, commit and push.

If the check fails in step 4 because of a change note, look at what happened to it in `main` after the branch was created. If it was added, move it to 0.4.0. If it was changed, put the old text back, and write a new note for 0.4.0 if the change needs one.

To release without a candidate, use the tag `v0.3.0`, publish a normal release, and in step 4 set the version to `released` with today's date. Push this right after the tag, because until then the check fails for each new commit in `main`.

## Fix bugs in a candidate

Fix them on the release branch, directly or with a pull request, and add or correct the [change note](../manual/AUTHORING.md#release-candidates) there. If a fix doesn't change any note, write a message for the testers instead. New features go into `main`, for the next version. Then merge the branch into `main`:

1. Run `git fetch origin` and `git merge --no-ff --no-commit origin/release/0.3`. Solve conflicts so that both changes still work. If something visible works differently in `main` than in the candidate, add a note for the version in development.
2. Run `python manual/tools/manage.py update`. It creates `ini-keys.yaml`, `scripting.yaml` and `commands.yaml` again, so don't solve their conflicts by hand.
3. Run `python manual/tools/manage.py check`, commit the merge and push.

If a fix is already in `main`, cherry-pick it onto the release branch, and change the `release` of its note there to the version of the branch. If the next merge into `main` has a conflict in this note, use the one from the release branch.

Rules for merging:

- Always merge with a merge commit. Never squash or rebase a release branch.
- Never merge `main`, or a branch that started from it, into a release branch. The release branch would get the version of `main`. The check doesn't notice this, and the next release would fail.
- Only maintainers merge a release branch, and only into `main`. Don't do it in a pull request: its own check passes, but if it is squashed, the check of `main` fails.
- Don't push anything else together with the merge. The notes of the candidate count for all changes in this push, so a missing note wouldn't be noticed.

## Publish another candidate or the final version

For another candidate, tag the last commit of the release branch, such as `v0.3.0-rc2`, and publish a pre-release. For the final version:

1. Tag the last commit of the release branch with `v0.3.0` and publish a normal release. If there are notes on the branch after the tag, step 2 fails.
2. In `main`, merge the release branch, unless Git says "Already up to date". Set 0.3.0 to `released` with today's date. You can push both together.

After this, the check fails for each new commit on the release branch until a patch version is opened there.

## Publish a patch

1. On the release branch, set 0.3.0 to `released` with the same date as in `main`, add 0.3.1 as `development`, set it in `CMakeLists.txt`, and set `GameVersionSerial` to 0. Commit this before the first fix.
2. Fix the bugs on this branch. Their notes are for 0.3.1. If the bug was in the released version, the fix needs a note of its own.
3. Merge the branch into `main`. The first time, there is a conflict in the version numbers and possibly in `GameVersionSerial`: keep those of `main`, and add 0.3.1 as `candidate`.
4. Tag the last commit of the branch with `v0.3.1`, publish it, and finish it in `main` like any other version.

A patch doesn't need candidates, but you can tag some. Then you can also write [messages for testers](../manual/AUTHORING.md#release-candidates).

After the branch of the next minor version was created, there can't be any more patches for the old one: `main` can only have one candidate, and the workflow stops if a later minor version has a tag. So release an open patch first, or remove it from `main` if there are no notes for it.

## If something goes wrong

If something is wrong with the release on GitHub, such as the pre-release mark, correct it there and start the workflow again under "Actions". Editing a release doesn't start it.

If the tag is on the wrong commit, delete the release and the tag, and create both again. Don't just move the tag, because the workflow would still use the old commit and stop.

The workflow `Engine release` stops before the build if:

- the tag was moved after the workflow started
- the tag isn't written like `v0.3.0` or `v0.3.0-rc1`
- the version in the tag isn't the version in `CMakeLists.txt`
- a tag with a label isn't marked as a pre-release on GitHub, or a tag without a label is
- a later minor version already has a tag
- the commit isn't on the release branch of this version, such as `origin/release/0.3`
- the release notes can't be created

Then it builds the game, checks the version of the build, and adds a zip file for each platform to the release.

## Release notes

The workflow writes the notes between two marker comments in the text of the release. Write your own text above them: what the version is about, a few highlights for players and for modders, and what people have to know before they install it. If the workflow runs again, only the text between the markers is replaced.

| Tag | Release notes |
| --- | --- |
| First candidate, or a release without candidates | All change notes |
| Later candidate | The notes that are new or changed since the last candidate and the new messages for testers, then all notes |
| Release after candidates | All notes, then those that are new or changed since the last candidate |

Breaking changes come first, with a link to their page in the manual and their migration steps. Then a collapsed list has all changes by category, including the breaking ones. The links only work when the change notes are in `main`, because the manual on the website is made from it. A later candidate, or a release after candidates, also gets a link to the commits since the last candidate.

To see the notes before you publish, run `python manual/tools/manage.py release-notes 0.3.0 --tag v0.3.0-rc1`. The first number never has a label, and the tag must exist in your repository. Without `--tag`, the command uses the notes in your folder and doesn't compare them with the last candidate. If there are no notes for this version, the command fails.

The last candidate is the highest candidate tag of the same version that comes before this tag and is part of its history. `rc10` is higher than `rc9`, and the final version is higher than all candidates.

## Release registry

`manual/data/releases.yaml` lists all versions. Each has one status:

| Status | Meaning | How many |
| --- | --- | --- |
| `development` | The version that this branch builds | Exactly one, the highest |
| `candidate` | A version that is being finished on its release branch, where it still has the status `development`. Only used in `main` | At most one, higher than all released versions |
| `released` | A published version with its `date`. Can't be changed any more | Any number |

A version goes from `development` to `candidate` or `released`, and from `candidate` to `released`, but never back to `development`. You can add a candidate directly, as for the first patch of a release. You can remove it as long as no change note is for this version.

Write versions with all three numbers and without build metadata (`+...`). The version in development must be the same as in `project(OpenTS VERSION ...)` in `CMakeLists.txt`. It can have a label, such as `0.4.0-beta`, which must be the same as `OPENTS_VERSION_PRERELEASE`. If there is no label, this has to be empty. Remove the label before a release, because the workflow only works for versions without one in this file. The label of a release candidate, such as `rc1`, comes from the Git tag and is never in this file. The version in `manual/site/package.json` has nothing to do with the version of OpenTS.

## Release checks

`manage.py check` makes sure that the change notes fit the versions. It needs all tags and release branches. Get them with `git fetch --tags <remote>` from the main repository of OpenTS. The remote is usually called `origin`, or `upstream` if you work in a fork.

"Base" means that the check compares with an older commit: the last commit, or the one that you choose with `--base-ref`. On GitHub, it is the commit before the push, or the base of the pull request. These checks treat a version as released only if it was already released in that commit, so you can merge a release branch and set its version to `released` in one push.

| Check | Fails if |
| --- | --- |
| New note (base) | A new change note isn't for the version in development or the candidate |
| Moved note (base) | The `release` of a note changed, unless both versions are the one in development or the candidate |
| Released note (base) | The category, targets or breaking state of a released note changed |
| Stable ID (base) | A note was deleted or renamed |
| Candidate | The notes of the candidate aren't the same as in the newest commit of its release branch that is merged, or is being merged, into the current commit |
| Released tag | The tag of a released version, such as `v0.2.0`, is missing or isn't merged, or its notes have other IDs, categories, targets or breaking states than now. The text can be different |
| Closed branch | The version in development already has its final tag, such as `v0.3.0`, and there are commits after it |
| Missing note (base) | The check found a change in the engine, such as a new INI key or a removed command, and there is no note about it for the version in development, now or in the base. The notes of a candidate only count if its branch is merged in the same push |
| Message for testers (base) | A new file in `manual/changes/rc/` isn't for the version in development or the candidate |

The check doesn't notice other changes in the code. For pull requests, a separate workflow requires a note for each change in `code/`, unless a maintainer adds the label `no change record`.

## Saves and network games

A saved game only loads if two things are the same as in the build that saved it: the version without its label, such as `0.3.0`, and `GameVersionSerial`. This number goes up with each commit that changes what is saved or what the simulation computes. [Versions](SAVE-FORMAT.md#versions) has the rules. If nothing of that kind changed between the last candidate and the final version, saves from the candidate still load in the final version.

In the LAN lobby, players can join a game if the version without its label and the OpenTS network product ID (`OPENTS` in `code/ipxgconn.h`) are the same. The lobby doesn't compare `GameVersionSerial`. In a match started by a client, the game doesn't compare versions, so everyone has to use the same build.

The product ID changes at most once per release, with the first change to a network packet or to what the simulation computes in a network game. Later changes only raise `GameVersionSerial`. Two builds of the same version can therefore still join each other, but may go out of sync.

Builds of different versions, such as 0.3.0 and 0.3.1, can't load each other's saves or meet in the LAN lobby.
