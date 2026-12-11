---
key: ProductionCategory
summary: Puts a buildable type in a separate production category, so it builds at the same time as other types of its kind.
see_also: ["system:production", "FactoryCategories", "Naval", "Factory"]
when_omitted:
  kind: context-dependent
  note: A UnitType with `Naval=yes` uses `Naval`. Every other type uses `Default`.
---

```ini title="rules.ini"
[MYTOWER]        ; a BuildingType registered in [BuildingTypes]
ProductionCategory=Defense
```

A player's house builds one object at a time for each kind and production category. A type in a category of its own therefore builds at the same time as the other types of its kind: with the example above, the player can build the tower while another structure is under construction.

A factory builds the categories its [`FactoryCategories=`](/keys/factorycategories/) lists. Without that key, these factories build each category:

| Value | Built by |
| --- | --- |
| `Default` | Every factory whose [`Factory=`](/keys/factory/) names the type's kind, except a vehicle factory with [`Naval=yes`](/keys/naval/#scope-buildingtype) |
| `Naval` | A vehicle factory with `Naval=yes` |
| `Defense` | A structure factory, such as a construction yard |

Values are matched without regard to case. An unrecognized value is ignored. [`[ProductionCategories]`](/formats/rules-registries/#production-categories) can add more values, and only a factory whose `FactoryCategories=` lists an added value builds it.

Without `FactoryCategories=`, no factory builds an infantry type, aircraft or vehicle in the `Defense` category, or an infantry type, aircraft or structure in the `Naval` category. A type set that way can be built only at a factory whose `FactoryCategories=` lists its category.

[Production categories](/systems/production/#production-categories) covers the rest, including what a computer house builds.
