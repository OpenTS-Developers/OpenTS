---
key: HunterSeeker
scope: side
label: Sides
summary: The hunter-seeker that the superweapon launches for players of this side.
section: superweapons#hunter-seekers
see_also: [HSBuilding]
when_omitted:
  kind: computed
  note: The first side uses [`GDIHunterSeeker`](/keys/gdihunterseeker/), and the second [`NodHunterSeeker`](/keys/nodhunterseeker/). Other sides have no hunter-seeker.
---

If the same file also sets [`GDIHunterSeeker`](/keys/gdihunterseeker/) or [`NodHunterSeeker`](/keys/nodhunterseeker/), the setting of the side is used. In a later file, such as a map, the two older settings replace it.
