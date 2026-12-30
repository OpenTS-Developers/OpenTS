---
key: ToProtect
summary: The AI sends other units to help when this unit is attacked.
section: base-attacked#defending-the-base
see_also: [ComputerBaseDefenseResponse]
when_omitted:
  kind: value
  value: "no"
---

The AI doesn't react to the hit that takes the unit below half of its health, the one that takes it below [`ConditionRed`](/keys/conditionred/), or the one that destroys it. So a unit that only survives a few hits may never get help.

Buildings don't need this setting, except those with [`UndeploysInto`](/keys/undeploysinto/) that aren't Construction Yards.
