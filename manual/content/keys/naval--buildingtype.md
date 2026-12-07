---
key: Naval
scope: buildingtype
label: Naval vehicle factory
see_also: ["Factory", "ProductionCategory", "system:production"]
when_omitted:
  kind: value
  value: "no"
---

```ini title="rules.ini"
[MYYARD]         ; a BuildingType registered in [BuildingTypes]
Factory=UnitType
Naval=yes
```

A structure with [`Factory=UnitType`](/keys/factory/) and `Naval=yes` builds only vehicles in the naval [production category](/keys/productioncategory/), such as those with [`Naval=yes`](/keys/naval/#scope-unittype). It builds no other vehicles, and an ordinary war factory builds no naval ones. The key has no effect on a structure whose `Factory=` names another kind.

The structure gets a [rally point](/systems/production/#rally-points) on the water beside it when it finishes building or is captured.

A computer house's naval vehicle factory builds nothing, because a computer house never builds a vehicle outside the default category.
