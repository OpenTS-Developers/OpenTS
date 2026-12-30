---
key: IsVeinhole
summary: Lets players click on veinhole monsters.
section: veins#veinhole-monsters
when_omitted:
  kind: value
  value: "no"
---

Only set it on the TerrainType in [`VeinholeTypeClass`](/keys/veinholetypeclass/). It doesn't turn a tree or rock into a veinhole monster.

With `no`, players can still attack the monster by clicking on the ground in its cell. If the `VEINHOLE` overlay has [`LegalTarget=no`](/keys/legaltarget/), they need Ctrl for this.
