---
key: Adjacent
summary: How many free cells may be between this building and the player's other buildings when it is placed.
section: base-adjacency#build-area
see_also: [BaseNormal]
when_omitted:
  kind: value
  value: "3"
---

With `0`, the building has to touch another one, but a corner is enough. With a negative number, players can't place it on the ground.
