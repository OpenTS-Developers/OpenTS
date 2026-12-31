---
key: IsTrain
summary: Makes the vehicle the engine or a car of a train.
section: movement-and-terrain#trains
when_omitted:
  kind: value
  value: "no"
---

The engine does 10,000 damage with the [`C4Warhead`](/keys/c4warhead/) to every unit and building in a cell that it enters, even to its owner's units. It takes 20 damage for each of them, so give it enough [`Strength`](/keys/strength/#scope-aircrafttype).

Units with [`Crushable=yes`](/keys/crushable/#scope-aircrafttype), the default for infantry, don't take this damage. If the engine has [`Crusher=yes`](/keys/crusher/), it crushes them instead, even if they belong to its owner or an ally.

A train can be stopped by:

- impassable terrain
- its owner's and allied buildings, but it only waits for their gates to open
- trees, walls and enemy gates that the engine can neither crush nor destroy with its weapon

An engine can't start backward. In a map, place it so that it faces the way it should go.

A train can leave the map and is then removed, unless its destination is inside the playable area or it belongs to a team whose script doesn't make it leave the map.

Infantry with [`VehicleThief=yes`](/keys/vehiclethief/) can't steal trains. A car with [`CarriesCrate=yes`](/keys/carriescrate/) only drops its crate if the map has [`TrainCrate=yes`](/keys/traincrate/), or if a trigger has turned this on.
