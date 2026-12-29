---
key: PadAircraft
summary: Aircraft that come free with landing pads. Only the first one in the list is given.
section: aircraft-operations#free-aircraft
see_also: ["system:production"]
when_omitted:
  kind: value
  value: ""
---

The others only matter for the [repair cost](/keys/separateaircraft/) of the pad.

The list doesn't limit which aircraft can be built, or where they can land. For that, use [`Factory`](/keys/factory/) and [`Helipad`](/keys/helipad/).

`none` empties the list. Without a value, the list of an earlier file is used.
