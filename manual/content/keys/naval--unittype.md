---
key: Naval
scope: unittype
label: Naval vehicle
see_also: ["ProductionCategory", "system:production"]
when_omitted:
  kind: value
  value: "no"
---

```ini title="rules.ini"
[MYBOAT]         ; a UnitType registered in [VehicleTypes]
Naval=yes
```

A vehicle with `Naval=yes` is built in the naval [production category](/keys/productioncategory/), at a vehicle factory with [`Naval=yes`](/keys/naval/#scope-buildingtype), and never at an ordinary war factory. A player can build it while an ordinary vehicle is under construction. It leaves from the naval factory, and only naval factories count toward its [multiple-factory](/systems/production/#more-than-one-factory) build time.

[`ProductionCategory=`](/keys/productioncategory/) overrides the key: a vehicle with `Naval=yes` and `ProductionCategory=Default` is built at ordinary war factories.

A computer house never builds a vehicle outside the default category.
