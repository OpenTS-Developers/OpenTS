---
title: The old options for recording and playing back games are removed
category: feature
release: 0.3.0
breaking: true
migration:
- Remove `-XX` and `-XY` from the command line of Debug builds, or the game doesn't start.
targets:
- type: command
  id: launch:record
  effect: removed
- type: command
  id: launch:playback
  effect: removed
- type: command
  id: launch:attract
  effect: removed
- type: key
  id: Frame
  effect: removed
- type: key
  id: Type
  scope: multiplayer-settings
  effect: removed
- type: key
  id: Coord
  effect: removed
- type: key
  id: Target
  effect: removed
- type: key
  id: Cell
  effect: removed
- type: key
  id: PrintCRC
  effect: removed
credit: [ZivDero]
---

The options `-XX` and `-XY` of Debug builds are gone. They recorded a game to `RECORD.BIN` and played it back, but the playback never got past the first frame. With one of them, the game now closes before it starts, as Release builds already did. `-ATTRACT`, which only had an effect on this playback, is ignored.

The game no longer reads `Frame`, `Type`, `Coord`, `Target`, `Cell` and `PrintCRC` in `[SyncBug]` of `sun.ini`. Only `PrintCRC` had an effect, and only during the playback.
