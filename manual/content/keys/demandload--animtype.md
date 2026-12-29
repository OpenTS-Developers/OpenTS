---
key: DemandLoad
scope: animtype
label: Animations
summary: Allows the SHP of the animation to be a loose file or in any archive, not only in a cached one.
section: animations#new-animations
see_also: ["Image", "NewTheater", "Theater"]
when_omitted:
  kind: value
  value: "no"
---

With [`Theater`](/keys/theater/#scope-animtype) or [`NewTheater`](/keys/newtheater/#scope-animtype), make a file for every theater. If one is missing, the animation is invisible there, because the game doesn't look for another file.
