---
key: AuxSound1
summary: Sound when an aircraft takes off, or when the construction of a building starts.
section: aircraft-operations#flying
see_also: [AuxSound2, DeploySound, Locomotor]
when_omitted:
  kind: value
  value: none
---

On buildings, [`DeploySound`](/keys/deploysound/#scope-buildingtype) sets the same sound and is used if both are set. `AuxSound1` has no effect on infantry or vehicles, unless they have the [locomotor](/keys/locomotor/) of aircraft.

`none` doesn't remove a sound that an earlier file has set.
