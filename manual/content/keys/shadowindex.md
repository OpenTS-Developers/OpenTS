---
key: ShadowIndex
summary: The layer of the voxel model that casts the shadow of a vehicle.
section: unit-artwork#voxel-models
see_also: ["Voxel"]
when_omitted:
  kind: value
  value: "0"
---

The layers are counted from `0`, in the order in which they are in the `.VXL`. Only this one casts a shadow, so choose the one that shows most of the outline of the vehicle. The turret and the barrel have no shadow.

Don't use a number that the model doesn't have, or the shadow is wrong or the game crashes.

Aircraft always use the first layer.
