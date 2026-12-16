---
title: Unload aircraft with the Deploy Object command
category: fix
release: 0.3.0
targets:
- type: command
  id: DeployObject
  effect: changed
- type: system
  id: aircraft-operations
  effect: changed
- type: key
  id: Passengers
  effect: changed
credit:
- JoyfulShush
- Rampastring
---

The Deploy Object command now accepts a loaded aircraft transport or a carryall carrying a vehicle, so an aircraft transport can unload its passengers with it and a carryall can set its vehicle down. Before, the command did nothing to aircraft.

A transport with nothing aboard no longer accepts the command. An empty vehicle transport used to switch to guard when it was given the command.

Rampastring is credited for the original Vinifera implementation this follows.
