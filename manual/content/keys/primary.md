---
key: Primary
summary: The weapon that a unit or building fires.
section: weapons#weapons
see_also: ["system:veterancy"]
when_omitted:
  kind: value
  value: none
---

At elite rank, a unit fires its [`Elite`](/keys/elite/) weapon instead, if it has one.

If an [upgrade](/systems/base-adjacency/#upgrades) has a `Primary`, the building uses it instead of its own, with the firing position of the upgrade. An upgrade can also [stop the building from firing](/keys/powersupbuilding/).

`none` removes the weapon.

Don't set a [`Secondary`](/keys/secondary/) without a `Primary`: vehicles and buildings then don't fire at all, and infantry crash the game when they fire.
