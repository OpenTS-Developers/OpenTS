---
key: AIBaseDefensesWithWalls
scope: side
label: Sides
summary: Lets the AI of this side build the base defenses at the end of its base plan even if it builds walls.
section: ai-base-building#base-defenses
see_also: [AIBaseDefensePlaceholders, AIBuildsWalls]
when_omitted:
  kind: computed
  note: "`yes` for the second side, `no` for all others."
---

The defenses are those of [`AIBaseDefensePlaceholders`](/keys/aibasedefenseplaceholders/). `yes` has no effect on a side without walls.

The defenses in the wall itself depend on [`AIWallTowers`](/keys/aiwalltowers/) and [`AIWallDefense`](/keys/aiwalldefense/) instead.
