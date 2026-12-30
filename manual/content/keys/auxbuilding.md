---
key: AuxBuilding
summary: A second building that the player has to own to get the superweapon.
section: superweapons#buildings-with-superweapons
when_omitted:
  kind: value
  value: none
---

When the player loses the last building of this type, the superweapon is lost too. A switched-off `AuxBuilding` still counts, but a building with [`DontScore=yes`](/keys/dontscore/) doesn't.

This setting has no effect on superweapons that come from an [upgrade](/systems/base-adjacency/#upgrades). Don't set an upgrade as the `AuxBuilding` either, or buildings never give the superweapon.
