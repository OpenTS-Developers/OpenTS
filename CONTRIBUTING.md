# Contributing to OpenTS

Bug reports, ideas, documentation and code are all welcome. [Building OpenTS](docs/BUILDING.md) explains how to build the game, and [Style](docs/STYLE.md) has the rules for the code.

## Before you start

Look for an existing issue or pull request first. For anything bigger than a simple fix, talk to a maintainer before you write code, in `#dev-chatter` or `#dev-forum` on [Discord](https://opents.net/discord). This applies to new features, to changes in how the game behaves, to replacing a part of the engine, and to everything that breaks existing mods or saves. Record the decision in a GitHub issue.

We don't have much time for reviews. Pull requests for the [next goals](README.md#state-and-plans) come first, and simple bug fixes when there is time. Work that prepares OpenTS for other compilers and systems can happen alongside. A large pull request that nobody has agreed to may wait for a long time or be closed.

Never commit files of the original game, SDKs that can't be shared, passwords, keys or tokens, personal data, settings of your editor, or build output.

## Changing the code

- Make one change per pull request. Put formatting, renaming and moving code into a separate pull request, so that they don't hide a change in how the game works.
- Use C++20 for new code and for code that you largely rewrite. Modernize other old code only where you change it anyway.
- Follow the naming and layout of the code around your change, and only format lines that you change.
- Don't rename placeholders such as `field_10C` unless you know what they are.
- Write new code so that it fits the planned [entity-component architecture](docs/STYLE.md#new-code).

The original game shows how something used to work, but OpenTS doesn't have to behave the same.

## Compatibility boundaries

Some changes break mods, maps, saves or multiplayer without any error during the build. Be careful with:

- INI settings and their defaults, and all file formats
- saves and replays
- network packets, and everything that affects the simulation, because it has to be the same for all players
- COM interfaces, and structures whose layout matters

Before you change one of these, find out how it works now and who depends on it. Add a test if you can, update the documentation in the same pull request, and explain what modders or players have to do if something stops working.

Builds only load saves of the same version, and only builds of the same version can play together. Two development builds with the same version number can still be incompatible. If you change what a save contains or what the simulation computes, raise the [serial number of the saves](docs/SAVE-FORMAT.md#versions). Changes to network packets or to the simulation can also need a new [network product ID](docs/RELEASING.md#saves-and-network-games). Only maintainers change the version number, as part of a [release](docs/RELEASING.md).

## Documentation

If players, modders or mappers can notice your change, update the [manual](manual/README.md) and add a [change note](manual/AUTHORING.md#lifecycle-records), including the steps for existing mods if they have to be changed. The skill [sync-opents-manual](.agents/skills/sync-opents-manual/SKILL.md) goes through all of this step by step. Ask your coding agent to use it, or follow it yourself.

Changes to the build, a file format or the way we work belong in the matching document in [docs](docs/README.md) or in this file. Describe what is there now, not what is planned.

To change how the manual itself is built or published, read [Maintaining](manual/MAINTAINING.md) first.

## Validation

Build and test what you have changed:

- Run the [tests](docs/BUILDING.md#tests). If you change the build itself, or code that depends on the compiler or on optimization, build both Debug and Release.
- If you change how the game works, try it in the game. A successful build doesn't show that it works.
- Don't add new compiler warnings. The old code still has some.
- New tests can't use files of the original game, because these aren't in the repository.

GitHub builds and tests every pull request that changes the engine, for Win32 and x64, as soon as it isn't a draft.

A pull request that changes `code/` also needs a change note. If players and modders can't notice the change, ask a maintainer for the label `no change record`.

## Pull requests

Open pull requests against `main`. While a release candidate is being tested, fixes for it go to its branch instead, such as `release/0.3`. Don't merge the release branch into yours. Maintainers merge it into `main`.

In the description, say:

- what you changed and why
- whether the game behaves differently now, and whether this is a fix or a deliberate change
- what could break, if you touched a [compatibility boundary](#compatibility-boundaries)
- what you built and tested, and what you didn't
- whether the documentation needed a change

Add a screenshot or a video if it helps. The pull request becomes a single commit, so give it a title that makes sense in the project history.

## Using AI

You are responsible for everything that you submit, no matter how it was made. Only use AI for work that you understand well enough to check, explain and maintain yourself. Check its code and text against the source code or the running game, because what an AI says isn't evidence, and edit them until they fit the project.

If you couldn't understand and maintain a change without AI, don't submit it. Ask a developer for a smaller task that is easy to check instead, such as researching a bug or testing a fix, and agree on what it includes.

Write issues, pull requests and comments yourself. A few words of your own are better than a long generated text. Don't name an AI as an author of a commit.

## License

Your contributions are published under the [license of the project](LICENSE.md), including its additional terms.
