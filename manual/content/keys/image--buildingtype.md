---
key: Image
scope: buildingtype
label: Buildings in art.ini
summary: SHP file of the building, if its name differs from the name of the section.
section: building-animations#building-image
when_omitted:
  kind: computed
  note: Uses the name of the section.
---

This only changes the main SHP. The game still gets the other settings and files from the section, which you choose with [`Image` in `rules.ini`](/keys/image/#scope-aircrafttype).

Don't use it together with [`Theater=yes`](/keys/theater/). Name the file after the section instead, such as `SOMEIMAGE.TEM` for `[SOMEIMAGE]`, because the game normally looks for this name even if `Image` is set.
