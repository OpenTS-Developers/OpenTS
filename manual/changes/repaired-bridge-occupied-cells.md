---
title: Fix repaired bridges staying blocked
category: fix
release: 0.3.0
targets:
- type: system
  id: terrain
  effect: changed
credit:
- ZivDero
---

If a high bridge fell with units on it, their cells still counted as occupied after the bridge was repaired. Other units had to drive around these cells, or couldn't cross the bridge at all if the cells blocked its whole width.
