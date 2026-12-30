---
key: Scatter
scope: global-rules
label: Global setting
summary: The IQ that a player needs for their units to move out of the way of attacks and of vehicles that would crush them.
section: base-attacked#iq
see_also: [IQ, PlayerScatter]
when_omitted:
  kind: value
  value: "3"
---

Units of a house with a lower `IQ` can still scatter for [other reasons](/systems/movement-and-terrain/#scattering).

With `0`, the units of human players scatter from threats too. For players, normally use [`PlayerScatter=yes`](/keys/playerscatter/) instead.
