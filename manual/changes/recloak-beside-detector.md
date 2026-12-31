---
title: Fix units cloaking again right next to a detector
category: fix
release: 0.3.0
targets:
- type: system
  id: cloaking
  effect: changed
- type: key
  id: Sensors
  effect: changed
credit:
- ZivDero
- JoyfulShush
---

A unit that was uncloaked by an enemy [detector](/systems/cloaking/#detectors) could cloak again while it was still next to it. Now it has to wait until the detector is gone, as buildings already do. In the air, aircraft and jumpjets can still cloak anywhere.

JoyfulShush is credited for the Vinifera fix that this follows.
