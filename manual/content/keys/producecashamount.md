---
key: ProduceCashAmount
summary: Credits that the building regularly pays its owner, or takes from them if the number is negative.
section: produce-cash#regular-payments
see_also: [ProduceCashDelay, ProduceCashBudget, ProduceCashStartup, Powered]
when_omitted:
  kind: value
  value: "0"
---

Damage to the building doesn't reduce the payments.

With a negative number, the building takes the owner's credits first and then their [stored Tiberium](/systems/harvesting/#stored-tiberium). If both run out, the owner doesn't go into debt, and the building isn't switched off.

Don't combine a negative number with [`Powered=yes`](/keys/powered/). Low power would stop the costs, and players could usually switch the building off to avoid them.
