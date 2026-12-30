---
title: Allow grounded aircraft to release survivors
category: feature
release: 0.3.0
targets:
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

A destroyed aircraft on the ground used to lose all passengers without giving experience, and never released a crew or a [vehicle thief](/systems/capture/#vehicle-thieves). Now its passengers can get out, and attackers get experience for passengers that die with it.

If no passenger gets out, the aircraft can release its thief or roll [`CrewEscape`](/keys/crewescape/) to release up to [`CrewCount`](/keys/crewcount/) crew infantry. Aircraft destroyed in the air still crash and lose their passengers.
