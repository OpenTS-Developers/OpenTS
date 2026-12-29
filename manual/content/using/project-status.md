---
title: Project status
summary: What OpenTS is, what works, what you need to play it, and where to download it.
category: getting-started
source_files:
  - README.md
  - docs/BUILDING.md
related:
  - type: using
    id: build-and-run
  - type: using
    id: game-data
---

OpenTS is a new version of the program behind Command & Conquer: Tiberian Sun. It is based on a reconstruction of the original engine, and gets fixes and new features for players and modders. It replaces the original `Game.exe`, but doesn't include the maps, graphics, sounds and movies.

It is a community project with open source code, under the GNU General Public License, version 3 or later. It isn't made or supported by Electronic Arts.

## Requirements

- Tiberian Sun, for example from Command & Conquer The Ultimate Collection. To play Firestorm, you also need [its files](/using/game-data/#firestorm).
- Windows 10, version 1903 or newer. OpenTS may also run on Linux with Wine, but this isn't supported.
- A processor with SSE4.1. AMD processors have had it since the FX series, and Intel processors since the later models of the Core 2.

## Downloads

Download a release from the [releases page](https://github.com/OpenTS-Developers/OpenTS/releases) on GitHub, and [extract it into the folder of the game](/using/game-data/#installing). There are two zips:

- `Win32` runs on all supported versions of Windows. Take this one if you aren't sure, because it has been played much more.
- `x64` only runs on 64-bit Windows.

Use the same one as the other players in a match, and keep using it for your saved games. Mixing the two [hasn't been tested](/using/compatibility-and-saves/).

To try the latest changes, download a [nightly build](https://nightly.link/OpenTS-Developers/OpenTS/workflows/engine-nightly/main), which is made once a day if something has changed, or a [push build](https://nightly.link/OpenTS-Developers/OpenTS/workflows/engine/main), which is made after every change to the engine. Take one with `Release` in its name. Those with `Debug` are for developers. These builds aren't tested like a release.

## State

OpenTS runs all of Tiberian Sun with Firestorm, version 2.03. For release 0.1.0, these parts were tested:

| Part | Tested |
| --- | --- |
| Campaigns of GDI, Nod and Firestorm | Played through |
| Skirmish | Played through |
| Saving and loading | Played through |
| LAN games | Less than the others |

OpenTS supports CnCNet and the CnCNet client. Since release 0.2.0, a [client](/formats/spawn-ini/) has been able to start matches, including games over the internet through a CnCNet tunnel.

The [release notes](/changes/) list what is new in each version.

## Plans

The project has these goals, in this order:

1. The features of Vinifera. Many of its settings [already work](/using/porting-vinifera-mods/)
2. New features, with those of Red Alert 2 and Yuri's Revenge as the goal

## Reporting a problem

Report it on [GitHub](https://github.com/OpenTS-Developers/OpenTS/issues), or ask on [Discord](https://opents.net/discord). These details help to find the cause:

- the version of OpenTS. To see it, press Ctrl+V in the main menu. If the game doesn't start, it is in the first lines of the [debug log](/using/debug-logging/#first-lines).
- what you did, what happened, and what you expected
- the mods that you use, and your version of Windows
- after a crash, the folder of the [crash report](/using/crash-reports/). After a multiplayer match that went out of sync, the [reports](/using/out-of-sync-reports/) of at least two players. For everything else, the [debug log](/using/debug-logging/).

These files can contain names and addresses, so [read them first](/using/debug-logging/#before-sharing-a-log). Don't attach files of the original game.
