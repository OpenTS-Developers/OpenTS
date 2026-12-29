---
key: Category
summary: Class of the unit or building, which only matters for civilians in the dropship loadout.
section: mission-settings#dropship-loadout
see_also: [Points, ThreatPosed]
when_omitted:
  kind: value
  value: none
---

Infantry with `Category=Civilian` isn't offered to the player, unless the mission has it in [`AllowableUnits`](/keys/allowableunits/). The [other values](/reference/enums/object-category/) have no effect, and neither does the setting on vehicles, aircraft and buildings.
