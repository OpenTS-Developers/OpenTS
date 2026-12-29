---
key: PipScale
summary: What the pips below a selected unit or building show.
section: band-selection#pips
see_also: [Passengers, Size, Ammo, Storage, MaxCharge, MaxPips, Pip]
when_omitted:
  kind: value
  value: none
---

Units with [`Passengers`](/keys/passengers/) above `0` only show their passengers, even with another value. So a transport can't show its ammo. Without `PipScale`, it has no pips.

Set `PipScale=Tiberium` on all harvesters. When a harvester of the AI is attacked at yellow health or below, it only drives back to its refinery early if at least one of its pips is filled.
