---
key: DeployTime
summary: How long a gate or the door of a war factory takes to open, and again to close, in minutes at 15 fps.
section: walls-and-gates#gates
see_also: ["Gate"]
when_omitted:
  kind: value
  value: "0"
---

With `0`, the gate or door opens and closes immediately.

On a building with [`WeaponsFactory=yes`](/keys/weaponsfactory/), the door opens and closes for each finished vehicle, and the vehicle only drives out when the door is fully open.

It doesn't change how long a vehicle takes to [deploy into a building](/keys/deploysinto/).
