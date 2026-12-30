---
title: Add CrewCount for vehicles and grounded aircraft
category: feature
release: 0.3.0
targets:
- type: key
  id: CrewCount
  effect: added
credit:
- JoyfulShush
---

Vehicles and aircraft can now set [`CrewCount`](/keys/crewcount/) to choose how many crew infantry can get out when they are destroyed and the [`CrewEscape`](/keys/crewescape/) roll succeeds. The default is `1`, and `0` or less releases no crew.
