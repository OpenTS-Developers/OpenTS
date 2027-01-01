---
title: Fix hotkeys, the sidebar and the radar working after Lock input
category: fix
release: 0.3.0
targets:
- type: action
  id: TACTION_LOCK_INPUT
  effect: changed
credit:
- ZivDero
- Rampastring
---

After the trigger action [Lock input](/mapping/actions/taction-lock-input/), players could still use hotkeys, the sidebar and the radar. Now only the [options menu](/commands/options/) works until [Unlock input](/mapping/actions/taction-unlock-input/).

The same applies after a mission has been won or lost, until it ends.

Rampastring is credited for the Vinifera fix that this follows.
