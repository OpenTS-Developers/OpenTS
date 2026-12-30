---
key: GDIWallDefenseCoefficient
summary: "Lets a harder AI build more towers with a base defense in its wall, for the first side in [Sides]."
section: ai-base-building#wall-towers
see_also: [AIWallDefenseCoefficient]
when_omitted:
  kind: computed
  note: "The first side uses its [`AIWallDefenseCoefficient`](/keys/aiwalldefensecoefficient/)."
---

This is the older way to set it. [`AIWallDefenseCoefficient`](/keys/aiwalldefensecoefficient/) in the section of the side does the same for every side. If the same file sets both, the setting of the side is used.
