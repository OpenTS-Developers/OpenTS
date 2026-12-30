---
key: NextScenario
summary: The next mission of the campaign if this one skips the map selection.
section: campaign-progression#fixed-order
see_also: [AltNextScenario, SkipMapSelect, OneTimeOnly]
when_omitted:
  kind: context-dependent
  note: The value from an earlier mission, or empty if none has set it.
---

Only works with [`SkipMapSelect=yes`](/keys/skipmapselect/). Always set both together, because without `NextScenario`, the game uses the name from an earlier mission.

Enter the name as in the `Scenario` of the stage in [`mapsel.ini`](/formats/mapsel-ini/), including the folder and the extension. Upper and lower case don't matter. If two stages that can follow have the same `Scenario`, the game uses the one with the lower color number.
