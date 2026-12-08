---
key: Factory
summary: The kind of object the BuildingType produces.
see_also: ["system:production"]
when_omitted:
  kind: value
  value: "none"
---

Write `UnitType`, `InfantryType`, `AircraftType` or `BuildingType` to make the structure produce vehicles, infantry, aircraft or structures. The name is matched without regard to case.

```ini title="rules.ini"
[MYWEAP] ; example war factory BuildingType
Factory=UnitType
```

A player's house has one production slot for each of these four kinds, plus one for naval vehicles and one for defenses when [`Naval=`](/keys/naval/) or [`ProductionCategory=`](/keys/productioncategory/) puts types there. All its structures that build for the same slot share it, so they build one object at a time between them. A second such structure can shorten build times instead, depending on [`MultipleFactory`](/keys/multiplefactory/); see [More than one factory](/systems/production/#more-than-one-factory).

A computer house shares a slot the same way only when [`AISharedQueues`](/keys/aisharedqueues/) lists it. Otherwise each of its factories builds separately, choosing whatever the house wants next of that kind.

The short names `Unit`, `Infantry`, `Aircraft` and `Building` also parse, but only a computer house's structures produce with them, and only for a slot that `AISharedQueues` does not list. A player's structure with a short name never produces anything, although it still counts toward the multiple-factory speed-up. Any other value, including an unrecognized one, leaves the structure producing nothing. [What counts as a factory](/systems/production/#what-counts-as-a-factory) covers how a player's order picks among the house's factories.
