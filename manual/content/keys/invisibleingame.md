---
key: InvisibleInGame
summary: Hides the building from everyone, even its owner.
section: cloaking#invisible-objects
see_also: [Invisible]
when_omitted:
  kind: value
  value: "no"
---

The building can't be selected or attacked, explosions don't damage it, and units move through it. If nothing should damage it, set [`Immune=yes`](/keys/immune/) too.

`InvisibleInGame=yes` also sets [`Invisible=yes`](/keys/invisible/) and [`RadarVisible=no`](/keys/radarvisible/), even if the section says something else.
