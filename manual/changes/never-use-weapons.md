---
title: Mark weapons that are never fired
category: feature
release: 0.3.0
targets:
- type: key
  id: NeverUse
  effect: added
credit:
- ZivDero
---

A weapon section in `rules.ini` can now set `NeverUse=yes`. No object chooses or fires such a weapon from either weapon slot, and it never makes a target legal, but its range still counts toward the radius of the area and patrol scans. A weapon launched without a slot, such as a splitting projectile's `AirburstWeapon` or the weapon a missile superweapon or trigger action names, still fires.
