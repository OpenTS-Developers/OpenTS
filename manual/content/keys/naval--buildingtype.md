---
key: Naval
scope: buildingtype
label: Naval vehicle factory
see_also: ["Factory", "FactoryCategories", "ProductionCategory", "system:production"]
when_omitted:
  kind: value
  value: "no"
---

```ini title="rules.ini"
[MYYARD]         ; a BuildingType registered in [BuildingTypes]
Factory=UnitType
Naval=yes
```

A structure with [`Factory=UnitType`](/keys/factory/) and `Naval=yes` builds only vehicles in the naval [production category](/keys/productioncategory/), such as those with [`Naval=yes`](/keys/naval/#scope-unittype). It builds no other vehicles, and an ordinary war factory builds no naval ones. The key has no effect on a structure whose `Factory=` names another kind. It stands for [`FactoryCategories=Naval`](/keys/factorycategories/), which overrides it when both are set.

With [`WaterBound=yes`](/keys/waterbound/#scope-buildingtype), the structure gets a [rally point](/systems/production/#rally-points) on the water beside it when it finishes building or is captured.

A computer house's naval vehicle factory builds the naval vehicles the house chooses, at the same time as its other vehicle factories build theirs. [Water-bound structures](/systems/ai-base-building/#water-bound-structures) describes where a computer house places a `WaterBound=yes` factory.
