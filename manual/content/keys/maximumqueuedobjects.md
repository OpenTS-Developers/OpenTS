---
key: MaximumQueuedObjects
summary: How many units can be queued behind the one being built.
section: production#build-queue
when_omitted:
  kind: value
  value: "5"
---

The limit is for all units in the same queue together, regardless of their type and the number of factories. When the queue is full, further orders are ignored, and the player hears the [`ScoldSound`](/keys/scoldsound/).

Don't set a negative number, or units stay in production when [`RecheckPrerequisites=yes`](/keys/recheckprerequisites/) should cancel them.
