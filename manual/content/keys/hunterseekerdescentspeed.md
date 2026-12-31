---
key: HunterSeekerDescentSpeed
summary: How fast hunter-seekers get lower, in leptons per frame.
section: superweapons#hunter-seeker-vehicles
see_also: [HunterSeekerAscentSpeed, HunterSeekerEmergeSpeed, HunterSeekerDescendProximity, HunterSeeker]
when_omitted:
  kind: value
  value: "0"
---

They do this when they dive at their target and after flying over higher ground.

With `0`, they don't dive at all, and with a low value, they are still high in the air when they explode. The target takes the full damage anyway, but the explosion may not damage the units around it. If the speed is very high, they can drop too low and have to climb again.
