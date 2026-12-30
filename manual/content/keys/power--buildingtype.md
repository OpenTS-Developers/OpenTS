---
key: Power
scope: buildingtype
label: Buildings
summary: Power that the building produces. A negative number is the power that it uses.
section: power#power-plants
when_omitted:
  kind: value
  value: "0"
---

An [upgrade](/keys/powersupbuilding/) also produces or uses its own `Power`. What it produces falls when the building that it is placed on is damaged.
