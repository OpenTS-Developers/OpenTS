---
key: MaxPips
summary: How many pips a selected unit or building has.
section: band-selection#pips
see_also: [PipScale, Passengers, Ammo, Storage, MaxCharge]
when_omitted:
  kind: context-dependent
  note: "Depends on [`PipScale`](/keys/pipscale/), see the table below."
---

| `PipScale` | Default | Highest number |
| --- | --- | --- |
| `Ammo` | The unit's [`Ammo`](/keys/ammo/), but at most 5 | Its `Ammo` |
| `Passengers` | The unit's [`Passengers`](/keys/passengers/), but at most 5 | Its `Passengers` |
| `Tiberium` on vehicles | 5 | No limit |
| `Tiberium` on buildings | 6 for each cell of the building's width, the first number of its [`Foundation`](/keys/foundation/#scope-buildingtype) | Its [`Storage`](/keys/storage/), or [`WeedCapacity`](/keys/weedcapacity/) with [`Weeder=yes`](/keys/weeder/#scope-buildingtype) |
| `Charge` | 8 | No limit |

For one pip per round of ammo, set `MaxPips` as high as `Ammo`.

`0` or a negative number hides the pips. Don't use it on harvesters, or the AI's harvesters [don't drive back early](/keys/pipscale/) when they are badly damaged.

With a high number, the pips of a unit extend far to its right, over whatever is next to it. On a building, 6 for each cell of its width fit along its edge.
