---
enum_id: PipScaleType
slug: pip-scale
title: Pip scale
summary: "What the pips below a selected unit or building can show."
representation: token
bindings:
  key_value_types: [PipScaleType]
  scripting_parameter_types: []
source_files: [code/pip.hh, code/ccini.cpp]
values:
  - { constant: PIPSCALE_AMMO, value: 1, input: "Ammo", meaning: "Remaining ammo, if [`Ammo`](/keys/ammo/) is above `0`. There are no empty pips, and the last pip only disappears when the ammo is used up. On hospitals and armories, the pips show how many infantry units they can still heal or promote." }
  - { constant: PIPSCALE_TIBERIUM, value: 2, input: "Tiberium", meaning: "Tiberium or veins in a vehicle or building with [`Storage`](/keys/storage/) above `0`. On a building with [`Weeder=yes`](/keys/weeder/#scope-buildingtype), all veins that its owner has stored, as a share of [`WeedCapacity`](/keys/weedcapacity/), even if the building has no `Storage`." }
  - { constant: PIPSCALE_PASSENGERS, value: 3, input: "Passengers", meaning: "[Passengers](/systems/transports/#passenger-pips) of a vehicle or aircraft with [`Passengers`](/keys/passengers/) above `0`." }
  - { constant: PIPSCALE_POWER, value: 4, input: "Power", meaning: "Shows no pips. A selected power plant shows the [power](/systems/power/#warnings-and-displays) of its owner as numbers without this setting." }
  - { constant: PIPSCALE_CHARGE, value: 5, input: "Charge", meaning: "Charge of a vehicle with a [mobile EMP](/systems/emp-pulse/#mobile-emp) and a [`MaxCharge`](/keys/maxcharge/) above `0`." }
---

Set one of these values as the [`PipScale`](/keys/pipscale/) of a unit or building. Without it, there are no pips. [`MaxPips`](/keys/maxpips/) sets how many there are.

Units with `Passengers` above `0` only show their passengers, even with another value.
