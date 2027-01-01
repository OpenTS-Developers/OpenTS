---
title: Fix CollateralDamageCoefficient being a resetting key
category: fix
release: 0.3.0
targets:
- type: key
  id: CollateralDamageCoefficient
  effect: changed
credit:
- ZivDero
- JoyfulShush
---

[`CollateralDamageCoefficient`](/keys/collateraldamagecoefficient/) is no longer a [resetting key](/formats/ini-syntax/#resetting-keys). If a map or a later rules file has the section of a unit or building without it, the value from the earlier file is now kept.

The default for cyborgs is now always `.66`, as for other infantry. Before, it was `.33` if a later file also had their section.

JoyfulShush is credited for the Vinifera fix that this follows.
