---
key: CrateTrigger
summary: Allows trigger events to react when the crate is picked up.
section: crates#crate-overlays
when_omitted:
  kind: value
  value: "no"
---

[Pickup Crate](/mapping/events/tevent-pickup-crate/) happens for the tag of the unit that picks up the crate, [Pickup Crate (any)](/mapping/events/tevent-pickup-crate-any/) regardless of which unit it is.

The overlay also needs [`Crate=yes`](/keys/crate/). If a trigger destroys the unit that picks up the crate, the crate stays on the map.
