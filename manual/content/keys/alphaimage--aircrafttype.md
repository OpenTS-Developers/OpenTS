---
key: AlphaImage
scope: aircrafttype
label: Units, buildings and other objects
summary: SHP file that brightens or darkens everything around the unit, building or other object. It doesn't move with a unit.
section: lighting#alpha-images
see_also: ["Image"]
when_omitted:
  kind: value
  value: ""
---

The light disappears when the building or unit is destroyed, sold, captured, cloaks, burrows or gets into a transport. It only comes back when the unit is on the map again, for example after it has left the transport. Low power, an EMP and switching the building off don't change it.

Overlays and smudges can't have an alpha image. If you want to remove the alpha image of an original building, set `AlphaImage=none`, because an empty value has no effect.
