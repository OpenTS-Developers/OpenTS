---
key: AuxSound2
summary: Sound when an aircraft is about to land, or when a building is sold or undeploys.
section: aircraft-operations#flying
see_also: [AuxSound1, UndeploySound, Locomotor]
when_omitted:
  kind: value
  value: none
---

On buildings, [`UndeploySound`](/keys/undeploysound/) sets the same sound and is used if both are set. `AuxSound2` has no effect on infantry or vehicles, unless they have the [locomotor](/keys/locomotor/) of aircraft.

`none` doesn't remove a sound that an earlier file has set.
