---
key: AltNextScenario
summary: The next mission instead of NextScenario if global variable 1 is set.
section: campaign-progression#fixed-order
see_also: [NextScenario, SkipMapSelect]
when_omitted:
  kind: context-dependent
  note: The value from an earlier mission, or empty if none has set it.
---

Only works with [`SkipMapSelect=yes`](/keys/skipmapselect/). The name has the same form as in [`NextScenario`](/keys/nextscenario/).

Also set it in later missions with `SkipMapSelect=yes` if the variable could still be set there, or the game uses the name from an earlier mission. If such a mission shouldn't branch, enter the same map as in `NextScenario`.
