---
title: Fix the AI ignoring secondary weapons that can hit aircraft
category: fix
release: 0.2.0
targets:
- type: system
  id: ai-base-building
  effect: changed
credit: [ZivDero, Rampastring]
---

When the AI rated its defenses against aircraft, it only looked at primary weapons. A unit or building didn't count if only its secondary weapon could hit aircraft. Now it does, which affects where in its base the AI sends new units.

Rampastring is credited for the fix in Vinifera, which this one is based on.
