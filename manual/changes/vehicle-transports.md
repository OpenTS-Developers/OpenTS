---
title: Allow vehicles to carry other vehicles, and large passengers to take up more room
category: feature
release: 0.2.0
targets:
- type: key
  id: IsVehicleTransport
  effect: added
- type: key
  id: SizeLimit
  effect: added
- type: key
  id: Size
  effect: added
  scope: aircrafttype
- type: key
  id: Passengers
  effect: changed
- type: system
  id: transports
  effect: added
- type: format
  id: save-games
  effect: changed
credit: [ZivDero, Rampastring]
---

With [`IsVehicleTransport=yes`](/keys/isvehicletransport/), a [transport](/systems/transports/) can carry vehicles as well as infantry.

[`Passengers`](/keys/passengers/) now sets the transport's capacity, and each passenger takes up as many spaces as its [`Size`](/keys/size/#scope-aircrafttype) specifies. Passengers with a `Size` above the [`SizeLimit`](/keys/sizelimit/) of the transport can't enter. If a mod sets neither of these two keys, its transports have room for as many passengers as before.

A vehicle that is unloaded now stops in the middle of its cell. It used to stop in one of the positions for infantry, where it was drawn in the wrong place and couldn't enter a service depot.

Vehicles can now also get out when their transport is destroyed, if they can stand in its cell. Before, only infantry could.
