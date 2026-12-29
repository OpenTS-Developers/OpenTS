---
key: GDIWallDefense
summary: "Sets how many towers with a base defense the AI builds in its wall, for the first side in [Sides]."
section: ai-base-building#wall-towers
see_also: [AIWallDefense]
when_omitted:
  kind: computed
  note: "The first side uses its [`AIWallDefense`](/keys/aiwalldefense/)."
---

This is the older way to set it. [`AIWallDefense`](/keys/aiwalldefense/) in the section of the side does the same for every side. If the same file sets both, the setting of the side is used.
