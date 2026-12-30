---
title: Fix Neutral and Special always being light gray in matches
category: fix
release: 0.3.0
targets:
- type: key
  id: Color
  effect: changed
- type: system
  id: countries
  effect: changed
credit:
- ZivDero
- CCHyper
- tomsons26
---

In skirmish and multiplayer, these two countries now have the [`Color`](/keys/color/#scope-housetype) from their section, as in missions. `Grey` is shown as `LightGrey`, because the original maps use both.

CCHyper and tomsons26 are credited for the Vinifera fix that this follows.
