---
key: ProduceCashDelay
summary: Frames between regular payments from the building.
section: produce-cash#regular-payments
see_also: [ProduceCashAmount, ProduceCashBudget]
when_omitted:
  kind: value
  value: "0"
---

With the default of `0`, the building never pays its [`ProduceCashAmount`](/keys/producecashamount/).

The first payment comes after one full delay. The delay normally starts when the building is finished, or at the start of the game if it is already on the map. Every capture starts it again.
