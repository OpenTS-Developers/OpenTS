---
key: AltImage
summary: SHP file that a visceroid uses while it attacks.
section: tiberium#visceroid-artwork
see_also: ["SmallVisceroid", "LargeVisceroid", "Image"]
when_omitted:
  kind: value
  value: ""
  note: A visceroid is invisible while it attacks.
---

It only works on vehicles with [`SmallVisceroid=yes`](/keys/smallvisceroid/#scope-unittype) or [`LargeVisceroid=yes`](/keys/largevisceroid/#scope-unittype). The file needs no section in `art.ini`.

The frames depend on the direction from the visceroid to its target. These are directions on the map, where north is up and to the right on the screen:

| Frames | Direction |
| --- | --- |
| 0 to 4 | West |
| 5 to 9 | Northwest |
| 10 to 14 | North |
| 15 to 19 | Northeast |
| 20 to 24 | East |
| 25 to 29 | Southeast |
| 30 to 34 | South |
| 35 to 39 | Southwest |
