---
key: SeparateAircraft
summary: Turns off the free aircraft that come with landing pads.
section: aircraft-operations#free-aircraft
see_also: ["system:production"]
when_omitted:
  kind: value
  value: "no"
---

With `no`, repairs are cheaper for one type of building: the first one in [`Dock`](/keys/dock/) of the first aircraft in [`PadAircraft`](/keys/padaircraft/). The average `Cost` of all aircraft in `PadAircraft` is subtracted from the building's `Cost` before the repair cost is calculated, even if the building doesn't have [`HoverPad=yes`](/keys/hoverpad/), but not if it has an aircraft as [`FreeUnit`](/keys/freeunit/).

So give `HoverPad=yes` to this building, and include the price of the aircraft in its `Cost`. If you don't want free aircraft, set `SeparateAircraft=yes`.
