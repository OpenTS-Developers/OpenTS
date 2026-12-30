---
key: GateCloseDelay
summary: Time from when a gate starts to open until it closes again, in minutes at 15 fps.
section: walls-and-gates#gates
see_also: ["Gate"]
when_omitted:
  kind: value
  value: "0"
---

The time includes [`DeployTime`](/keys/deploytime/). If `GateCloseDelay` isn't longer than that, the gate closes as soon as it is fully open and nothing is in it.
