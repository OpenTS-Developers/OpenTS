---
key: AttackingAircraftSightRange
summary: How far a player's aircraft reveals the map when it fires near or into the shroud, in cells.
section: map-visibility#aircraft
see_also: [Sight]
when_omitted:
  kind: value
  value: "5"
---

Set it higher than the [`Sight`](/keys/sight/) of the aircraft, because they already reveal that much of the map while they fly. The map is revealed around the aircraft, not around the target.

It is used when there is shroud at the target, at the aircraft or in some of the cells near the aircraft. Fog alone isn't enough.
