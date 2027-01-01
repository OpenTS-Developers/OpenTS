---
key: AuxBuilding
summary: A second building that the player has to own to get the superweapon.
section: superweapons#buildings-with-superweapons
when_omitted:
  kind: value
  value: none
---

When the player loses the last building of this type, the superweapon is lost too. A switched-off `AuxBuilding` still counts. Buildings with [`DontScore=yes`](/keys/dontscore/) don't count. If it is an [upgrade](/systems/base-adjacency/#upgrades), at least one building with this upgrade has to be switched on.

This setting has no effect on superweapons that come from an upgrade.
