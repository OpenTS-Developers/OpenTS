---
key: AV
summary: Makes units and buildings with this weapon look only for vehicles as targets.
section: projectile-flight#projectile-targets
when_omitted:
  kind: value
  value: "no"
---

This only applies when a unit or building looks for targets itself. When a player or a team script orders it to attack something, or when it retaliates, it can fire at everything that `AA`, `AG`, `AN` and `AS` allow. To hit vehicles on land, the projectile still needs `AG=yes`.

- If the unit has a second weapon without `AV=yes`, it also looks for the targets of that one.
- Landed aircraft count as vehicles, and so do buildings with [`UndeploysInto`](/keys/undeploysinto/) that aren't Construction Yards.
- `AV` has no effect on the weapons of aircraft.
