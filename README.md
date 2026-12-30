<p align="center">
  <img src="https://raw.githubusercontent.com/OpenTS-Developers/.github/main/assets/opents-logo.png" alt="OpenTS" width="512">
</p>

<p align="center">
  <a href="https://github.com/OpenTS-Developers/OpenTS/releases"><img src="https://img.shields.io/github/downloads/OpenTS-Developers/OpenTS/total?label=downloads" alt="Downloads"></a>
  <a href="https://github.com/OpenTS-Developers/OpenTS/actions/workflows/engine.yml"><img src="https://github.com/OpenTS-Developers/OpenTS/actions/workflows/engine.yml/badge.svg" alt="Engine build"></a>
  <a href="https://opents-developers.github.io/OpenTS/"><img src="https://github.com/OpenTS-Developers/OpenTS/actions/workflows/manual-pages.yml/badge.svg" alt="Manual"></a>
  <a href="https://www.patreon.com/c/ZivDero"><img src="https://img.shields.io/badge/Patreon-ZivDero-F96854?logo=patreon&logoColor=white" alt="Patreon"></a>
</p>

# OpenTS

OpenTS is an open-source engine for *Command & Conquer: Tiberian Sun Firestorm*. It is a reconstruction of the original engine in C++, with fixes and new features for players and modders.

This is a community project. It isn't affiliated with or endorsed by Electronic Arts.

## Playing

Install the [Tiberian Sun Client](https://www.moddb.com/mods/tiberian-sun-client). It is the complete game with OpenTS, and you can also play online with it.

OpenTS needs Windows 10 version 1903 or newer and a processor with [SSE4.1](docs/BUILDING.md#supported-target).

If something doesn't work, ask on [Discord](https://opents.net/discord) or report it on [GitHub](https://github.com/OpenTS-Developers/OpenTS/issues).

## Modding

The [manual](https://opents-developers.github.io/OpenTS/) has all INI settings, map triggers and file formats, and explains how to port an existing mod.

You can download the engine without the client. It doesn't include the maps, graphics, sounds and movies of the game.

- [Releases](https://github.com/OpenTS-Developers/OpenTS/releases) are the tested versions.
- [Nightly builds](https://nightly.link/OpenTS-Developers/OpenTS/workflows/engine-nightly/main) are made once a day if something has changed.
- [Push builds](https://nightly.link/OpenTS-Developers/OpenTS/workflows/engine/main) are made after every change to the engine, so the latest one is the newest build there is.

Nightly and push builds aren't tested like a release. Take one with `Release` in its name.

If you aren't sure, take `Win32`, which also runs on 64-bit Windows. Use the same build as the other players in a match, and keep using it for your saved games.

## State and plans

The campaigns, skirmish and multiplayer are all playable, and OpenTS supports [CnCNet](https://cncnet.org) and its client for online games. The [release notes](https://opents-developers.github.io/OpenTS/changes/) list what is new in each version.

These are the next goals, in this order:

1. The features of [Vinifera](https://github.com/Vinifera-Developers/Vinifera), an extension of the original engine.
2. New features, with those of Red Alert 2, Yuri's Revenge and the engine extensions for Yuri's Revenge as the goal.

In the original code, all game objects belong to one deep class hierarchy, and much of the game is hard-coded in these classes. The code is moving step by step toward an entity-component architecture, so that less is hard-coded and the engine is easier to extend. There won't be a complete rewrite, and the game stays playable the whole time. Support for other compilers and systems is being prepared in the same way, but OpenTS doesn't run on them yet.

## Development

You need Visual Studio 2022 and CMake. [Building OpenTS](docs/BUILDING.md) has the commands. The [developer documentation](docs/README.md) is about the code style, some of the file formats and the history of the project.

Read [CONTRIBUTING.md](CONTRIBUTING.md) before you open a pull request. For anything bigger than a simple fix, talk to a maintainer before you start.

OpenTS is based on a matching decompilation of Tiberian Sun 2.03: the original functions were reconstructed in C++ until they compiled to the same machine code as in the original game. Much of the code comes from other Command & Conquer games, whose source code Electronic Arts has released. [History](docs/HISTORY.md) has the details, and [ACKNOWLEDGEMENTS.md](ACKNOWLEDGEMENTS.md) lists the people and projects behind this work.

## License

OpenTS is licensed under the GNU General Public License, version 3 or later. For the parts that come from Electronic Arts, there are additional terms at the end of [LICENSE.md](LICENSE.md). The licenses of the libraries are in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
