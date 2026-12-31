---
key: IsoRoot
scope: theater
label: Theaters
summary: Name of the theater's archive for tiles, without the extension.
section: theaters#new-theaters
see_also: [Root, Suffix]
when_omitted:
  kind: context-dependent
  note: "`ISOTEMP` for `TEMPERATE`, `ISOSNOW` for `SNOW`, and the name of the theater for all others."
---

The archive isn't required, because the tiles can also be in any other archive. Don't put SHP files or the palettes `<Root>.PAL` and `UNIT<Suffix>.PAL` into it, because the game normally doesn't find them there.

The name can have up to 16 characters.
