---
title: Fix the wrong result for players at the end of a match
category: fix
release: 0.3.0
targets:
- type: system
  id: leaving-a-match
  effect: changed
- type: format
  id: launch-request
  effect: changed
credit:
- ZivDero
- Rampastring
---

The winner of a match could get the defeat message. Now everyone gets their own result.

Defeated players now win with a human ally who is still in the match. If only AI allies are left, they still lose.

Rampastring is credited for the Vinifera fix that this follows.
