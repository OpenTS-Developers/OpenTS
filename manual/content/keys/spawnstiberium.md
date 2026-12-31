---
key: SpawnsTiberium
summary: Makes a terrain object a Tiberium tree, which plants Tiberium around it.
section: tiberium#tiberium-trees
see_also: [TiberiumToSpawn]
when_omitted:
  kind: value
  value: "no"
---

The second half of the frames in the SHP has to be the shadow frames, because the tree plants its Tiberium when the first half has played. The tree uses the unit palette, not the theater palette, and is drawn 16 pixels higher than other terrain objects.

Without [`Immune=yes`](/keys/immune/#scope-aircrafttype), warheads with [`Wood=yes`](/keys/wood/) can destroy the tree. It then explodes and does 100 damage with the [`C4Warhead`](/keys/c4warhead/).
