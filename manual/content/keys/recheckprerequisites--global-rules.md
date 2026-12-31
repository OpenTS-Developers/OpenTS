---
key: RecheckPrerequisites
scope: global-rules
label: Global setting
summary: Removes units and buildings from the sidebar when the player loses a prerequisite, and cancels their production.
section: production#prerequisites
see_also: [Prerequisite, BuildLimit, "system:sidebar"]
when_omitted:
  kind: value
  value: "no"
---

With `no`, players can continue to build a type after they have lost a prerequisite, as long as they have a factory for it.

With `yes`, units of this type are also removed from the queue, and a finished building that hasn't been placed yet is canceled. Buildings also disappear from the sidebar when the player loses the last Construction Yard that can build [for their country](/systems/production/#owners).
