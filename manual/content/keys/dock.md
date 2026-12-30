---
key: Dock
summary: The buildings where a harvester unloads or an aircraft lands.
section: [harvesting#harvesters, aircraft-operations#landing-pads]
see_also: ["DockUnload", "Harvester"]
when_omitted:
  kind: value
  value: "none"
---

A harvester only collects Tiberium while its owner has at least one building from this list. Otherwise it stops and switches to the `Guard` mission.

For aircraft, the order matters when they look for a landing pad by themselves: they only use the second type if their owner has no free building of the first, and so on.

Give every armed aircraft at least one, or it can stay in the air after an attack. Unarmed aircraft don't need it, because they normally land at the destination of their order.

`none` empties the list.
