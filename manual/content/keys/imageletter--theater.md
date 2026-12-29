---
key: ImageLetter
scope: theater
label: Theaters
summary: Second letter in the names of buildings and other artwork that differs between theaters.
section: theaters#new-theaters
see_also: [NewTheater, Theater]
when_omitted:
  kind: context-dependent
  note: "`T` for `TEMPERATE`, `A` for `SNOW`, and none for all others."
---

With `D`, the building `GACNST` uses `GDCNST.SHP`. Every building and overlay with [`NewTheater=yes`](/keys/newtheater/) needs a file with the new letter, or it is invisible. To use the artwork of temperate or snow, set `T` or `A` instead. Without a letter, the names in `art.ini` are used unchanged.

The second letter is only replaced if it is the `ImageLetter` of any theater. This has two side effects:

- Choose a letter that isn't the second one in other names. With `I`, the building `CITY01` would also need new files.
- If no theater has the letter `A`, for example because you removed `SNOW` from `[Theaters]`, `GACNST` is used in every theater.
