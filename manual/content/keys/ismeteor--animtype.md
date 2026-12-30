---
key: IsMeteor
scope: animtype
label: Animations
summary: Makes the animation fly in from a distance and strike as a meteor. Needs a negative MinZVel.
section: debris#meteors
see_also: ["Bouncer", "MinZVel", "MaxXYVel", "CraterLevel", "IsTiberium", "Spawns"]
when_omitted:
  kind: value
  value: "no"
---

It doesn't need [`Bouncer=yes`](/keys/bouncer/), which has no effect on meteors.

It always starts about 50 to 70 frames of flight away from its target. So a faster meteor comes from farther away.

Its [`Report`](/keys/report/#scope-animtype) plays where it starts, which can be far from the target. For a sound where it lands, set [`ExpireSound`](/keys/expiresound/#scope-animtype).
