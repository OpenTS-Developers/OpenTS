---
key: CarryOverMoney
summary: Share of the money from the previous mission that the player gets in this one.
section: campaign-progression#carry-over
see_also: [CarryOverCap, TimerInherit]
when_omitted:
  kind: value
  value: "0"
---

For example, `0.5` or `50%` is half of the money. Values above `1` work like `1`.

The game limits the result to [`CarryOverCap`](/keys/carryovercap/). Its default is `0`, so nothing carries over until you set it too.
