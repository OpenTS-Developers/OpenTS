---
key: DamageToInfantry
summary: The damage infantry take from a cell of this Tiberium type.
when_omitted:
  kind: value
  value: "-1"
  note: The type's `Power` divided by ten, rounded down, and at least 1.
---

The value is the damage infantry take each time they finish moving into a cell of this type. `-1` uses the type's [`Power`](/keys/power/#scope-tiberium) divided by ten, rounded down, and at least 1. `0`, or a negative value other than `-1`, deals no damage.

Infantry whose type sets [`TiberiumProof=yes`](/keys/tiberiumproof/), or that have the Tiberium-proof [veteran ability](/systems/veterancy/#abilities), take no damage. [Tiberium](/systems/tiberium/#damage) covers how the damage is applied, including the visceroid a death can leave.
