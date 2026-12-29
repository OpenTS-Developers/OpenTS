---
key: NodBaseDefenseCoefficient
summary: "Sets how many base defenses the AI builds between its other buildings, for the second side in [Sides]."
section: ai-base-building#base-defenses
see_also: [AIBaseDefenseCoefficient]
when_omitted:
  kind: computed
  note: "The second side uses its [`AIBaseDefenseCoefficient`](/keys/aibasedefensecoefficient/)."
---

This is the older way to set it. [`AIBaseDefenseCoefficient`](/keys/aibasedefensecoefficient/) in the section of the side does the same for every side. If the same file sets both, the setting of the side is used.
