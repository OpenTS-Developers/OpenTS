---
key: DropPodWeapon
summary: Weapon that falling drop pods fire at their landing place.
section: drop-pods#weapon
when_omitted:
  kind: value
  value: none
---

:::danger
Choose a weapon with a `Damage` above `0` and a warhead with an [`AnimList`](/keys/animlist/), or the game crashes when a drop pod fires.
:::

The smoke trail is always the animation `SMOKEY`. Without a weapon, there is no trail either.

To remove a weapon that an earlier rules file sets, use `DropPodWeapon=none`. An empty value has no effect.

A pod doesn't fire while a unit or building of its owner or an ally is on the cell where it is going to land. The experience of the infantry and the [`Firepower`](/keys/firepower-housetype/) of its country don't change the damage.

List the weapon in [`[Weapons]`](/formats/rules-registries/). Otherwise, the numbers of other weapons can change, and [Do Explosion At](/mapping/actions/taction-do-explosion/) actions in existing maps may use the wrong one.
