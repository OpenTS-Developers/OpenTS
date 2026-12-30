---
key: RegionSize
summary: How large an area without cliffs can be on a random map, from 0 to 100. Higher values make fewer cliffs.
section: map-generation#cliffs-and-hills
see_also: [Accessibility, Ruggedness, Biome]
when_omitted:
  kind: value
  value: "0"
  note: The most cliffs.
---

In the dialog, this setting is called Cliffs, although a higher value means fewer of them.

The generator splits large areas of land into parts at different heights. With `0`, this happens to areas with more than about 5% of the map, and with `100`, to those with more than about half of it. So even with `100`, there can be some cliffs. Rivers can have cliffs too, regardless of this setting.
