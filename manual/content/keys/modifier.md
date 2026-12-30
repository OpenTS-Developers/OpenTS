---
key: Modifier
summary: Damage percentage for an armor type, either for all warheads that have no value for it or for a single warhead.
section: warheads#new-armor-types
see_also: ["BaseArmor", "Verses"]
when_omitted:
  kind: context-dependent
  note: "`100%` for an armor type. A warhead uses its [`Verses`](/keys/verses/) or the settings of the armor type."
---

An armor type with a [`BaseArmor`](/keys/basearmor/) ignores its own `Modifier`.

In a warhead, add the name of the armor type, such as `Modifier.plate=25%`. The warhead then does 25% of its damage to this armor type, regardless of the percentage for its [`BaseArmor`](/keys/basearmor/). Write the name with the same upper and lower case as in `[ArmorTypes]`, and the five original ones in lower case, or the line is ignored.

This line is used instead of the value in [`Verses`](/keys/verses/) of the same file. A `Verses` in a later file replaces it if its list is long enough.

Percentages are cut to whole numbers. If you need more precision, write `0.335` instead of `33.5%`.
