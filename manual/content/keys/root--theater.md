---
key: Root
scope: theater
label: Theaters
summary: Name of the theater's control file, general palette and first archive, without the extension.
section: theaters#new-theaters
see_also: [IsoRoot, Suffix]
when_omitted:
  kind: context-dependent
  note: "`TEMPERAT` for `TEMPERATE`, `SNOW` for `SNOW`, and the name of the theater for all others."
---

The default of a new theater is its name in `[Theaters]`. The control file and the palette are required: without `<Root>.ini`, the theater has no ground and the game can crash, and without `<Root>.PAL`, it has wrong colors.

The name can have up to 16 characters.
