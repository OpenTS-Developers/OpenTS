---
key: NoThreat
summary: "Units and buildings on this mission aren't attacked automatically."
section: target-selection#unit-missions
when_omitted:
  kind: value
  value: "no"
---

They can still be attacked by order, and by enemies that return fire. The AI can also choose them as targets for its aircraft, its Ion Cannon and teams with an order to attack this type of building, and hunter-seekers attack them too.

A unit outside a team usually switches to another mission when it is damaged, and is then attacked like any other. To prevent this, set [`Zombie=yes`](/keys/zombie/) on the mission too.
