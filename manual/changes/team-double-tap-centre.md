---
title: Pressing a control group hotkey twice moves the view to the group
category: feature
release: 0.2.0
targets:
- type: command
  id: TeamSelect_1
  effect: changed
- type: command
  id: TeamSelect_2
  effect: changed
- type: command
  id: TeamSelect_3
  effect: changed
- type: command
  id: TeamSelect_4
  effect: changed
- type: command
  id: TeamSelect_5
  effect: changed
- type: command
  id: TeamSelect_6
  effect: changed
- type: command
  id: TeamSelect_7
  effect: changed
- type: command
  id: TeamSelect_8
  effect: changed
- type: command
  id: TeamSelect_9
  effect: changed
- type: command
  id: TeamSelect_10
  effect: changed
credit: [ZivDero, dkeeton]
---

If the player presses a [Select Team](/commands/teamselect-1/) hotkey twice within half a second, the view now moves to the group, unless its first unit is already on the screen. This doesn't work if the first one is a building. Pressing it once only selects the group, as before. The [Center Team](/commands/teamcenter-1/) hotkeys still do both with one press.

dkeeton is credited for the ts-patches version that this follows.
