---
title: Guarding objects drop targets they may no longer fire at
category: fix
release: 0.3.0
targets:
- type: system
  id: target-selection
  effect: changed
- type: system
  id: cloaking
  effect: changed
credit:
- Derflammenwerfer
---

An infantry, vehicle or human-owned aircraft on Guard could keep an invalid target while the target stayed in range, causing it to hold fire on a target it could not shoot instead of looking for another. It now drops such a target and scans for another, as it would for a target out of range. Temporary refusal conditions, such as low power or reload times, preserve valid targets.
