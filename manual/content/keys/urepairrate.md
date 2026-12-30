---
key: URepairRate
summary: Time between two repair steps on a service depot, in minutes at 15 fps.
section: repair#service-depots
when_omitted:
  kind: value
  value: ".016"
---

The first step comes shortly after the unit has stopped on the service depot. With `0` or a negative number, there is a step in every frame.
