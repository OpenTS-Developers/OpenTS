---
key: NeverUse
summary: The weapon is never fired, but its range is used when a unit looks for targets around the area it guards.
section: weapons#secondary-weapon
see_also: [Primary, Secondary, GuardRange]
when_omitted:
  kind: value
  value: "no"
---

The range is used on the [`Area Guard` mission](/reference/enums/mission/): the unit looks for targets up to twice the [`Range`](/keys/range/#scope-weapontype) of the weapon with the longer range, but at most 16 cells away. On the `Patrol` mission, it is the same, but at least 7 cells. On the `Guard` mission, the unit only chooses targets that its normal weapon can reach. The range isn't used if the unit has a [`GuardRange`](/keys/guardrange/).

Set this weapon as `Secondary`, with a normal `Primary`. It then needs no `Projectile` or `Warhead`. As the `Primary`, it is for units that [explode but can't attack](/systems/destruction-and-debris/#unarmed-units). A unit that only has weapons with `NeverUse=yes` ignores all targets.
