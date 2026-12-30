---
key: ProduceCashBudget
summary: Total number of credits that the building pays before it stops.
section: produce-cash#regular-payments
see_also: [ProduceCashAmount, ProduceCashDelay, ProduceCashResetOnCapture]
when_omitted:
  kind: value
  value: "0"
---

The last payment is smaller if less than [`ProduceCashAmount`](/keys/producecashamount/) is left. The bonus from [`ProduceCashStartup`](/keys/producecashstartup/) doesn't count toward the budget.

If `ProduceCashAmount` is negative, the budget limits how much the building takes from its owner. Each time, the full amount counts, even if the owner can't pay it.

A building that [undeploys](/keys/undeploysinto/) has its full budget again after it is deployed.
