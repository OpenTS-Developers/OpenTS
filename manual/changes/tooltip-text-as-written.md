---
title: Fix tooltips with a percent sign or very long text
category: fix
release: 0.2.0
targets:
- type: system
  id: sidebar
  effect: changed
credit:
- ZivDero
---

A `%` in a name or [`Description`](/keys/description/#scope-aircrafttype) could show random numbers in the tooltip or crash the game, and a text of 256 bytes or more had wrong characters at the end. Now both appear correctly.
