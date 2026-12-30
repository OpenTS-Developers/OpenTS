---
key: RepairDelay
summary: How long the AI waits after it starts to repair a building before it repairs the next one, in minutes at 15 fps.
section: difficulty#repairs-and-walls
see_also: ["system:repair"]
when_omitted:
  kind: value
  value: ".02"
  note: "This is a [resetting key](/formats/ini-syntax/#resetting-keys). Repeat it in every rules file or map that has the section of the difficulty level, or it is reset to `.02`."
---

The wait is random, between a quarter of the value and twice the value. With `0`, the AI doesn't wait.

It doesn't change how long a repair takes. For that, use [`RepairRate`](/keys/repairrate/).
