---
key: TargetZoneScan
summary: Whether vehicles and infantry that search the whole map also choose targets that they can't drive or walk to.
section: target-selection#targets-that-cant-be-reached
see_also: ["MovementZone"]
when_omitted:
  kind: value
  value: "Same"
---

| Value | Targets |
| --- | --- |
| `Same` | Only those that the unit can drive or walk to |
| `InRange` | The same, and all targets that are closer than the `Range` of its weapon to a place that the unit can get to |
| `Any` | All. The unit may then drive to the shore and stop there, out of range |

It also determines which buildings a team can choose in the script missions [46](/mapping/missions/tmission-attack-building-with-property/) and [47](/mapping/missions/tmission-moveto-building-with-property/). One unit in the team that can choose the building is enough.
