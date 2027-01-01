---
key: Repairable
summary: Lets players, engineers and the AI repair a building.
section: repair#building-repair
when_omitted:
  kind: value
  value: "yes"
---

`Repairable=no` has a few more effects:

- The AI doesn't sell the building when it is short of credits.
- Infantry with [`C4=yes`](/keys/c4/) can't blow it up. If it is ordered to attack the building, it walks in and is lost without doing any damage.
- If the building is a [bridge repair hut](/keys/bridgerepairhut/), players can't send an engineer there to repair the bridge.

It doesn't stop enemy engineers from capturing or damaging the building. Set [`Capturable=no`](/keys/capturable/) for that.

`Repairable` has no effect on units.
