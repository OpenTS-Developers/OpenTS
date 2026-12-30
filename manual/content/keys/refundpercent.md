---
key: RefundPercent
summary: Share of the cost that players get back for selling.
section: production#selling
see_also: ["system:repair"]
when_omitted:
  kind: value
  value: ".5"
---

The refund doesn't depend on the damage. The AI always gets the full cost back, unless you set a [`Soylent`](/keys/soylent/).

For a building with a [`FreeUnit`](/keys/freeunit/), the refund includes the cost of the unit, although the player keeps it. With `1`, a player who builds and sells a refinery gets the harvester for free. To prevent this, set a `Soylent` on the building.
