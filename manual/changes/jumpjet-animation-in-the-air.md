---
title: Fix jumpjets using the wrong animations in the air and on the ground
category: fix
release: 0.3.0
targets:
- type: key
  id: Sequence
  effect: changed
- type: key
  id: JumpJet
  effect: changed
- type: system
  id: locomotors
  effect: changed
credit:
- ZivDero
- CCHyper
- tomsons26
---

A [jumpjet](/systems/locomotors/#jumpjets) on the ground played `FireFly` when it fired. Now it plays `FireUp` or `FireProne`, like other infantry. Between shots in the air, it now plays `Hover` instead of `Ready`.

The shot is still fired at the frame in [`FireUp`](/keys/fireup/), or in [`FireProne`](/keys/fireprone/) if the jumpjet lies down.

CCHyper and tomsons26 are credited for the Vinifera fix that this follows.
