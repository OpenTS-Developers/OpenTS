---
title: Fix spies helping all players with the same country
category: fix
release: 0.2.0
targets:
- type: system
  id: capture
  effect: changed
credit: [ZivDero]
---

When a [spy](/systems/capture/#spies) entered a building, all players with the same country as the spy's owner could look into it. When they selected it, they saw its pips and its "Primary" label, what a factory was producing, and at a power plant the power of its owner. With a radar building, they also saw everything that the units and buildings of its owner saw. Now only the owner of the spy does.
