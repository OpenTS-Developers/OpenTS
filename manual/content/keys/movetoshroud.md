---
key: MoveToShroud
summary: Allows players to order the unit to places under the shroud.
section: movement-and-terrain#orders-into-the-shroud
see_also: [Sight, AllowShroudedSubteranneanMoves]
when_omitted:
  kind: value
  value: "yes"
  note: "`no` for aircraft."
---

With `no`, a player's new units also ignore a [rally point](/systems/production/#rally-points) under the shroud. Subterranean units do so even with `yes`, unless you set [`AllowShroudedSubteranneanMoves=yes`](/keys/allowshroudedsubteranneanmoves/).
