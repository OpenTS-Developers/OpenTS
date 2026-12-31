---
title: Fix games going out of sync when units or buildings with Invisible=yes are attacked
category: fix
release: 0.3.0
targets:
- type: key
  id: Invisible
  effect: changed
credit:
- ZivDero
---

Whether a weapon could be fired at a unit or building with [`Invisible=yes`](/keys/invisible/) depended on whether the player at this computer owned it. The same was true for the moment at which it finished cloaking or uncloaking, if it could cloak. So multiplayer games went out of sync, and in missions and skirmish the AI could attack the player's invisible units and buildings.

Now nobody except the owner can attack it without [sensor coverage](/systems/cloaking/#sensor-coverage) there, and it cloaks and uncloaks like any other unit or building.
