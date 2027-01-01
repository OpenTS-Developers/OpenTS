---
key: Powered
summary: Whether the building needs power for its weapons and some other functions.
section: power#buildings-that-need-power
when_omitted:
  kind: value
  value: "no"
---

`Powered=yes` normally only has an effect during low power if the building also has a negative [`Power`](/keys/power/#scope-buildingtype). There are two exceptions: a building that [produces cash](/systems/produce-cash/) stops, and a [cloak generator](/systems/cloaking/) normally can't start its field.

It also lets the player [switch off](/systems/power/#switching-buildings-off) a building that uses no power. The trigger action [Turn off building](/mapping/actions/taction-turn-off-attached/) needs one of the two as well: `Powered=yes` or a negative `Power`.

On an [upgrade](/keys/powersupbuilding/), `Powered` has no effect. To stop the weapon of an upgrade during low power, set `Powered=yes` and a negative `Power` on the building that it is placed on.
