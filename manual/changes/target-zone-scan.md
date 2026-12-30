---
title: Allow ships to attack targets on the coast without an order
category: feature
release: 0.3.0
targets:
- type: key
  id: TargetZoneScan
  effect: added
credit: [ZivDero, Rampastring]
---

Vehicles and infantry that look for targets on the whole map ignored everything that they couldn't drive or walk to. So ships didn't attack buildings on the shore. With [`TargetZoneScan=InRange`](/keys/targetzonescan/), they also choose targets that their weapon has in range from a place that they can get to, and with `Any`, all targets. The default is `Same`, which works as before.

The script missions that send a team to a certain type of building use the setting of each member too.
