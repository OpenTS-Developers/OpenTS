---
key: Rate
scope: mission-behavior
label: Missions
summary: Time until units and buildings on this mission decide again what to do, in minutes at 15 fps.
section: target-selection#reaction-time
see_also: ["system:repair"]
when_omitted:
  kind: value
  value: ".016"
---

With `0`, they do it nearly every frame.

In `[Repair]`, `Rate` also affects how long an [armory](/systems/repair/#armories) takes to promote infantry, together with [`IRepairRate`](/keys/irepairrate/).

`Rate` has no effect in `[Sleep]`, `[Harmless]`, `[Ambush]`, `[Return]`, `[Stop]` and `[QMove]`. In `[Attack]`, it doesn't matter for buildings.
