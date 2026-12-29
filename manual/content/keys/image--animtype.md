---
key: Image
scope: animtype
label: Animations
summary: Name of the SHP file, without the extension.
section: animations#new-animations
see_also: [End, Theater, NewTheater]
when_omitted:
  kind: computed
  note: The name of the animation.
---

If the file doesn't exist, the game uses the one with the name of the animation. With [`DemandLoad=yes`](/keys/demandload/#scope-animtype), the animation is invisible instead.
