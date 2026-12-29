---
key: HunterSeekerEmergeSpeed
summary: How fast hunter-seekers rise at takeoff, in leptons per frame.
section: superweapons#hunter-seeker-vehicles
see_also: [HunterSeekerAscentSpeed, HunterSeekerDescentSpeed, HunterSeeker]
when_omitted:
  kind: value
  value: "0"
---

They only start to fly toward their target when they are at their [`FlightLevel`](/keys/flightlevel/#scope-aircrafttype). With `HunterSeekerEmergeSpeed=0`, they never take off.

When they climb later, [`HunterSeekerAscentSpeed`](/keys/hunterseekerascentspeed/) is used.
