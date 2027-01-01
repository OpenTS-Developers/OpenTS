---
key: AIBaseDefenseCoefficient
scope: side
label: Sides
summary: Sets how many base defenses the AI of this side puts between the other buildings in its base plan.
section: ai-base-building#base-defenses
see_also: [AIBaseDefensePlaceholders]
when_omitted:
  kind: computed
  note: "The first side uses [`GDIBaseDefenseCoefficient`](/keys/gdibasedefensecoefficient/), and the second [`NodBaseDefenseCoefficient`](/keys/nodbasedefensecoefficient/). If these are missing, and for all other sides, it is `1`."
---

With `0`, the AI doesn't build these defenses. The number is rounded down, so `1.2` only adds a defense if there would be at least 5 of them.

If a later file, such as a map, sets [`GDIBaseDefenseCoefficient`](/keys/gdibasedefensecoefficient/) or [`NodBaseDefenseCoefficient`](/keys/nodbasedefensecoefficient/), it replaces the value of the first or second side.
