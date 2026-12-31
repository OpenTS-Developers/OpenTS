---
key: Infiltrate
summary: Lets infantry be sent into enemy buildings. Spies need it.
section: capture#spies
when_omitted:
  kind: value
  value: "no"
---

Only use it together with [`Agent=yes`](/keys/agent/). Without an ability, the infantry walks into the building and is lost.

[`Engineer=yes`](/keys/engineer/#scope-infantrytype) and [`C4=yes`](/keys/c4/) turn it on automatically, even if the section says `Infiltrate=no`. If a map or a later rules file removes one of them from infantry, set `Infiltrate=no` there too, or the infantry can still walk into buildings and is lost.

In the team mission [Spy on bldg @ waypt...](/mapping/missions/tmission-spy/), all members with `Infiltrate=yes` go to the building, including engineers. Spies only enter it there if they have no weapon and the building has `Capturable=yes`.
