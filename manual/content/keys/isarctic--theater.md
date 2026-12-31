---
key: IsArctic
scope: theater
label: Theaters
summary: Makes trees and other terrain objects block the parts of a cell that are set for snow.
section: theaters#snow-and-ice
see_also: [IsIceGrowthEnabled, TemperateOccupationBits, SnowOccupationBits]
when_omitted:
  kind: context-dependent
  note: "`yes` for `SNOW`, `no` for all others."
---

They then use [`SnowOccupationBits`](/keys/snowoccupationbits/) instead of [`TemperateOccupationBits`](/keys/temperateoccupationbits/). The numbers of waypoints are also black instead of light gray.

On random maps, the lighting is darker by a quarter, and there are no veinholes.

The key doesn't change the artwork of the theater, and ice needs [`IsIceGrowthEnabled`](/keys/isicegrowthenabled/).
