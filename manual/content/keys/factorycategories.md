---
key: FactoryCategories
summary: The production categories a factory builds.
see_also: ["ProductionCategory", "Factory", "AIParallelProduction", "system:production"]
when_omitted:
  kind: context-dependent
  note: A `Factory=UnitType` structure with `Naval=yes` builds `Naval`, a `Factory=BuildingType` structure builds `Default` and `Defense`, and every other factory builds `Default`.
---

```ini title="rules.ini"
[MYDEFYARD]      ; a BuildingType registered in [BuildingTypes]
Factory=BuildingType
FactoryCategories=Defense ; builds only defenses
```

A factory builds a type only when this list names the type's [production category](/keys/productioncategory/) and [`Factory=`](/keys/factory/) names the type's kind. With the example above, the structure builds `ProductionCategory=Defense` structures and no other structures. A vehicle factory with `FactoryCategories=Default,Naval` builds both ordinary and naval vehicles.

| Name | Category |
| --- | --- |
| `Default` | Types without `ProductionCategory=`, except a UnitType with [`Naval=yes`](/keys/naval/#scope-unittype) |
| `Naval` | Naval vehicles |
| `Defense` | Types with `ProductionCategory=Defense` |
| A name that [`[ProductionCategories]`](/formats/rules-registries/#production-categories) adds | Types whose `ProductionCategory=` names it |

Separate names with commas. Case and spaces around a name do not matter. An unknown name is ignored and noted in the debug log. An empty `FactoryCategories=` leaves a factory that builds nothing. Only a factory that lists an added category builds it. The key overrides [`Naval=yes`](/keys/naval/#scope-buildingtype) on the same structure.

A factory that builds several categories counts toward each of them for the [multiple-factory adjustment](/systems/production/#more-than-one-factory), and it can be the [primary factory](/systems/production/#the-primary-factory) of each. A factory that releases ships should set [`WeaponsFactory=no`](/keys/weaponsfactory/), so that each vehicle is placed on a free cell beside it, where a ship can reach the water.

A computer house's factory builds one object of its own at a time across all its categories unless its type sets [`AIParallelProduction=yes`](/keys/aiparallelproduction/). Base planning needs a [`BuildConst`](/keys/buildconst/) construction yard, so a computer house uses a structure factory with other categories only while it also owns a construction yard.
