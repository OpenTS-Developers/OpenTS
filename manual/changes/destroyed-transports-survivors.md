---
title: Allow transports to release crew when no passenger gets out
category: feature
release: 0.3.0
breaking: true
targets:
- type: system
  id: transports
  effect: changed
- type: system
  id: destruction-and-debris
  effect: changed
- type: system
  id: capture
  effect: changed
credit:
- JoyfulShush
---

Vehicles with [`Passengers`](/keys/passengers/) above `0` used to never release a crew when destroyed, even when they were empty. Now a vehicle or grounded aircraft transport can roll [`CrewEscape`](/keys/crewescape/) if none of its passengers get out.

If one or more passengers get out, neither the crew nor a [vehicle thief](/systems/capture/#vehicle-thieves) gets out. Previously, a thief still got out of a stolen vehicle transport when passengers escaped.
