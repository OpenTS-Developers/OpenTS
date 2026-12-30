---
title: Allow vehicles and aircraft to have more than one crew member
category: feature
release: 0.3.0
targets:
- type: key
  id: CrewCount
  effect: added
- type: system
  id: destruction-and-debris
  effect: changed
credit:
- JoyfulShush
---

[`CrewCount`](/keys/crewcount/) sets how many infantry units get out of a destroyed vehicle or aircraft if its [crew](/systems/destruction-and-debris/#vehicle-and-aircraft-crews) survives. Before, vehicles always had one, and aircraft had none.
