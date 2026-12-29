---
key: GuardArea
summary: The minimum IQ at which idle units of the AI switch to Area Guard instead of Guard.
section: base-attacked#iq
see_also: ["system:target-selection"]
when_omitted:
  kind: value
  value: "4"
---

On [`Area Guard`](/systems/target-selection/#area-guard), units chase enemies that come near and can return afterward.

This applies to armed infantry and vehicles, engineers and vehicle thieves. In a house that the player controls, it only applies to armed vehicles. Units in a team switch to `Guard`.
