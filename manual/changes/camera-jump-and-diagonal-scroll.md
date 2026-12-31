---
title: Add hotkeys to scroll diagonally and to jump to an edge of the map
category: feature
release: 0.2.0
targets:
- type: command
  id: ScrollNorthEast
  effect: added
- type: command
  id: ScrollSouthEast
  effect: added
- type: command
  id: ScrollSouthWest
  effect: added
- type: command
  id: ScrollNorthWest
  effect: added
- type: command
  id: JumpCameraWest
  effect: added
- type: command
  id: JumpCameraEast
  effect: added
- type: command
  id: JumpCameraNorth
  effect: added
- type: command
  id: JumpCameraSouth
  effect: added
credit: [ZivDero, CCHyper]
---

Four new hotkeys scroll the view [northeast](/commands/scrollnortheast/), [southeast](/commands/scrollsoutheast/), [southwest](/commands/scrollsouthwest/) or [northwest](/commands/scrollnorthwest/), like the ones that already existed for the four main directions. Four others jump to the [west](/commands/jumpcamerawest/), [east](/commands/jumpcameraeast/), [north](/commands/jumpcameranorth/) or [south](/commands/jumpcamerasouth/) edge of the map. None of them has a default key.

CCHyper is credited for the Vinifera hotkeys that this follows.
