---
title: Set aircraft salvo size and fix ammunition use with CurleyShuffle=no
category: feature
release: 0.3.0
targets:
- type: key
  id: Salvo
  effect: added
- type: key
  id: CurleyShuffle
  effect: changed
credit:
- JoyfulShush
---

Set `Salvo` on an aircraft type to choose how many shots it can fire per round of ammunition. For strafing aircraft, the setting limits firing attempts per pass.

With `CurleyShuffle=no`, a hovering aircraft could keep firing from one position without spending ammunition. It now spends one round at the start of each salvo.
