---
key: Carryall
summary: Lets an aircraft pick up a vehicle and drop it off somewhere else.
section: transports#carryalls
see_also: ["Landable", "Passengers", "Dock", "Totable"]
when_omitted:
  kind: value
  value: "no"
---

Don't set [`Passengers`](/keys/passengers/) on a carryall. It can't pick up a vehicle while infantry is aboard, and the infantry can get out after a move order. Use a separate aircraft for infantry.

The game plays the animation `CARYLAND` whenever a carryall lands, or `DROPLAND` if it has [`IsDropship=yes`](/keys/isdropship/). If your mod replaces the list `[Animations]` in `rules.ini`, keep both in it, or the game crashes.
