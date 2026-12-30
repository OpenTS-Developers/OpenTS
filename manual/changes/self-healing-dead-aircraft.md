---
title: Fix self-healing aircraft recovering after they are shot down
category: fix
release: 0.2.0
targets:
- type: system
  id: repair
  effect: changed
credit: [ZivDero, JoyfulShush]
---

An aircraft that heals itself healed while it was falling and climbed back up, regardless of how often it was shot down. Now it crashes like any other aircraft.

This only matters for mods, because no original aircraft has [`SelfHealing=yes`](/keys/selfhealing/) or the [ability](/systems/veterancy/#abilities) `SELF_HEAL`.
