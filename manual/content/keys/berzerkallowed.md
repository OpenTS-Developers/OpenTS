---
key: BerzerkAllowed
summary: Lets cyborgs go berserk when a hit takes them below half of their health.
section: capture#cyborgs
see_also: ["Cyborg", "ConditionRed"]
when_omitted:
  kind: value
  value: "no"
---

A berserk cyborg switches to the `Area Guard` mission and from then on also attacks its own and allied units and buildings. Cyborgs of the AI go berserk too, but they hardly ever attack their own side.

A hit that also takes the cyborg to red health doesn't make it go berserk. With the default [`ConditionRed`](/keys/conditionred/) of `.5`, nearly every hit that takes the cyborg below half of its health does this, so set a lower one.

The [Go Berzerk](/mapping/actions/taction-go-berzerk/) trigger action and the [Go Berzerk](/mapping/missions/tmission-berzerk/) team mission work on all infantry, even with `BerzerkAllowed=no`.
