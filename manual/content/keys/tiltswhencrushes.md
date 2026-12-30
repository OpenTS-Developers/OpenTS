---
key: TiltsWhenCrushes
summary: Makes a vehicle tilt when it drives over a sandbag wall and crushes it.
section: movement-and-terrain#crushing
see_also: ["Crusher"]
when_omitted:
  kind: value
  value: "yes"
---

It only works on the 1st overlay in `[OverlayTypes]` (`GASAND`), and only for vehicles with the drive or mech [locomotor](/systems/locomotors/).

With `no`, the vehicle still rocks a little, as on every other crushable overlay.
