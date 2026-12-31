---
key: BaseNormal
summary: Allows players to place other buildings near this one.
section: base-adjacency#build-area
see_also: [Adjacent]
when_omitted:
  kind: value
  value: "yes"
---

Set it to `no` on the deployed form of combat vehicles, such as artillery. Otherwise, players can build next to a deployed vehicle anywhere on the map.

Captured buildings also extend the build area, even civilian ones, unless they have `BaseNormal=no`.

The sections of a [laser fence](/keys/laserfence/) are separate buildings, so set `BaseNormal=no` on them too if players shouldn't build next to the fence.
