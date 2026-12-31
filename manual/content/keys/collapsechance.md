---
key: CollapseChance
summary: Chance that an explosion makes a destroyable cliff collapse, in percent.
section: terrain#cliffs
see_also: ["IsRailgun", "IsSonic"]
when_omitted:
  kind: value
  value: "100"
---

With `0`, cliffs never collapse.

A [sonic wave](/keys/issonic/) gets this chance again in every frame for each cell of the cliff that it hits. So it is much more likely to bring down the cliff than a single explosion.
