---
key: TrailerAnim
scope: animtype
label: Animations
summary: The animation that it leaves behind as a trail. Also set TrailerSeperation, or the game crashes.
section: animations#trails
see_also: ["TrailerSeperation", "Bouncer", "IsMeteor"]
when_omitted:
  kind: value
  value: none
---

Don't use one that loops without end, or all pieces of the trail stay on the map.

Don't set the animation itself as its trail, or as the trail of its trail, or the game can freeze.
