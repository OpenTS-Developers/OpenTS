---
key: TunnelSpeed
summary: How fast subterranean units dig in and surface. Higher is faster.
section: locomotors#subterranean-units
see_also: [ROT, MovementZone, AllowShroudedSubteranneanMoves]
when_omitted:
  kind: value
  value: "1"
---

It doesn't change their speed underground. It is multiplied by the unit's own [`Speed`](/keys/speed/#scope-aircrafttype) for sinking and rising, and by its [`ROT`](/keys/rot/#scope-aircrafttype) for tilting down before that. Sinking and rising never get slower than 5 leptons per frame.
