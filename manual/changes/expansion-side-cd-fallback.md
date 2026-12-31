---
title: Fix Firestorm missions not starting without E01SCD01.MIX or E01SCD02.MIX
category: fix
release: 0.2.0
targets:
- type: format
  id: mix
  effect: changed
credit:
- ZivDero
---

A mission of an expansion now also starts if the [archive for its side](/formats/mix/#side-archives) is missing, which is `E01SCD01.MIX` or `E01SCD02.MIX` for Firestorm. The game then uses `SIDECD01.MIX` or `SIDECD02.MIX`. Before, the mission stopped with `Unable to read scenario!`, even if these contained all files that it needed.
