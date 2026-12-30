---
key: Sensors
summary: Makes the unit or building uncloak enemy units and buildings next to it.
section: cloaking#detectors
see_also: [SensorsSight, SensorArray]
when_omitted:
  kind: context-dependent
  note: "`yes` for infantry, `no` for everything else."
---

Infantry has `Sensors=yes` by default, even civilians and engineers. So any infantry that isn't allied uncloaks a building when it walks up to it. Set `Sensors=no` to prevent that.

Units on the ground and buildings can't cloak again until the detector has left.

The [ability](/systems/veterancy/) `SENSORS` only uncloaks units, not buildings.

Aircraft and jumpjets in the air don't find anything with this key. Jumpjets use [`CloakDetectionRadius`](/keys/cloakdetectionradius/) instead.
