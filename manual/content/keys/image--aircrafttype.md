---
key: Image
scope: aircrafttype
label: Units, buildings and other objects
summary: The name of the artwork file and of the art.ini section for this unit, building or other object.
section: unit-artwork#image-files
see_also: [Voxel, Theater, NewTheater]
when_omitted:
  kind: computed
  note: "The ID of the unit, building or other object. Always set it for projectiles."
---

A building can use [a different SHP](/keys/image/#scope-buildingtype) from the one with this name. [Projectiles](/systems/projectile-flight/#projectile-artwork) always need an `Image`, even if it is the same as their ID.

:::danger
A voxel animation needs `<Image>.VXL`, or the game crashes when it appears. It also needs `<Image>.HVA`, or it is invisible after a saved game is loaded. With [`ShareSource`](/keys/sharesource/), it works without these files at first, but is invisible after a saved game is loaded.
:::
