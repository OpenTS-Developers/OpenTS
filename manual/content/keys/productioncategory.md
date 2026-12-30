---
key: ProductionCategory
summary: Production category, so that the unit or building can be built at the same time as others.
section: production#production-categories
see_also: ["FactoryCategories", "Naval", "Factory"]
when_omitted:
  kind: context-dependent
  note: "`Naval` for vehicles with `Naval=yes`, and `Default` for everything else."
---

If no factory for this type of unit builds the category, players can't build the unit, and it doesn't appear on the sidebar. For example, infantry in `Defense` needs a barracks with `Defense` in its [`FactoryCategories`](/keys/factorycategories/).
