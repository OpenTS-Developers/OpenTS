---
title: VeteranCap now limits all promotions, not only those by kills
category: balance
release: 0.2.0
targets:
- type: key
  id: VeteranCap
  effect: changed
credit:
- JoyfulShush
---

With the default of `1`, [`VeteranCap`](/keys/veterancap/) now also limits [promotions without kills](/systems/veterancy/#promotion-without-kills) to veteran rank. This applies to armories, veteran crates, [`InitialVeteran`](/keys/initialveteran/), the [`VeteranLevel`](/keys/veteranlevel/) of reinforcements, drop pods and the [Make Elite](/mapping/actions/taction-make-elite/) action. The same limit applies to units that a map places with experience. If a Make Elite action is used on something that is already elite, it becomes a veteran.

To get elite units from these again, set `VeteranCap` in `[General]` of `rules.ini` to `2` or more.
