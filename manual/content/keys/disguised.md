---
key: Disguised
summary: Shows infantry to enemies as a different infantry type. Units and buildings normally don't attack it automatically.
section: capture#disguise
see_also: [Disguise, DetectDisguise, AIDetectDisguise, "system:target-selection"]
when_omitted:
  kind: value
  value: "no"
---

Set a [`Disguise`](/keys/disguise/) too. Without one, the infantry looks like itself, only in the color of the enemy player who sees it.

When an enemy player points at the infantry, its name is "Enemy Soldier", as for other infantry. With [`Nominal=yes`](/keys/nominal/), it's the name of the disguise.
