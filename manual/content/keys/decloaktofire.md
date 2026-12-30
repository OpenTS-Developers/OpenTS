---
key: DecloakToFire
summary: Makes a unit or building uncloak before it fires this weapon.
section: cloaking#uncloaking
see_also: [Cloakable, Underwater]
when_omitted:
  kind: value
  value: "yes"
---

With `yes`, the unit or building has to uncloak completely before it can fire. Aircraft can already fire while they fade.

With `no`, firing doesn't restart [`CloakDelay`](/keys/cloakdelay/) either. But a unit that is already visible doesn't cloak while it has a target in range.

If a unit or building has two weapons, the one that it [chooses for the target](/systems/weapons/#secondary-weapon) counts.

For the primary weapon of a building with [`SAM=yes`](/keys/sam/), set `no`, or the building never fires while it is cloaked.
