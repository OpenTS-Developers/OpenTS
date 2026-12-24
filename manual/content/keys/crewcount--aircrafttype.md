---
key: CrewCount
scope: aircrafttype
label: Vehicle or aircraft type
see_also: [Crewed, CrewEscape, Crew]
when_omitted:
  kind: value
  value: "1"
---

```ini title="rules.ini"
[SOMETECHNO]    ; Example TechnoClass
Crewed=yes
CrewCount=3
```

`CrewCount` sets how many crew infantry a crewed vehicle or a stationary aircraft on the ground can produce after its [`CrewEscape`](/keys/crewescape/) roll succeeds. The default is `1`. The count is read from the vehicle or aircraft type, and it does not change the number of survivors released by a structure.

The crew still needs a valid [`Crew`](/keys/crew/) or [`Technician`](/keys/technician/) type. Each member is placed only if it can enter the wreck's cell; placement stops at the first failure, so earlier members remain and the result can be lower than `CrewCount`. A vehicle or aircraft with passengers that escape does not also release crew. A value of `0` or less produces no crew.
