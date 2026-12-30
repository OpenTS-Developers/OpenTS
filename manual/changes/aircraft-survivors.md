---
title: Passengers and crews can now get out of aircraft that are destroyed on the ground
category: feature
release: 0.3.0
targets:
- type: key
  id: Crewed
  effect: changed
- type: system
  id: destruction-and-debris
  effect: changed
- type: system
  id: transports
  effect: changed
- type: system
  id: capture
  effect: changed
- type: system
  id: veterancy
  effect: changed
credit:
- JoyfulShush
---

Everyone aboard used to die. Now [passengers](/systems/transports/#losing-a-transport) get out as they do from a vehicle. If no passenger gets out, the [crew](/systems/destruction-and-debris/#vehicle-and-aircraft-crews) of an aircraft with [`Crewed=yes`](/keys/crewed/) can get out, or the [thief](/systems/capture/#vehicle-thieves) who stole it. In the air, everyone still dies.

`Crewed` had no effect on aircraft before. If an aircraft shouldn't have a crew, set it to `no`.

Passengers that die in an aircraft on the ground now give [experience](/systems/veterancy/#kills) to the attacker.
