---
key: RepairRate
summary: Time between two steps when a building is repaired, in minutes at 15 fps.
section: repair#building-repair
see_also: ["SelfHealRate"]
when_omitted:
  kind: value
  value: ".016"
---

:::danger
Set it to `.0012` or higher. With a lower value, the game can crash as soon as a building is repaired.
:::

Units and buildings that [heal themselves](/systems/repair/#self-healing) use it too, unless you set [`SelfHealRate`](/keys/selfhealrate/) or [`SelfHealingRate`](/keys/selfhealingrate/). Service depots have their own setting, [`URepairRate`](/keys/urepairrate/).
