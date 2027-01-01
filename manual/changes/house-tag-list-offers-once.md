---
title: Fix a hang with repeating triggers about credits, losses or attacks on a house
category: fix
release: 0.3.0
targets:
- type: system
  id: trigger-springing
  effect: changed
credit: [ZivDero]
---

A trigger with a [persistent tag](/systems/trigger-springing/#persistence) and an event about its house, such as [Credits exceed...](/mapping/events/tevent-credits/), could fire without end in a single frame while the event remained true. The game then hung. This happened unless the trigger's tag was the first tag of this house. Now such a trigger fires once per frame.

When a trigger with a volatile tag fired, the next tag of the same house could be skipped. Now all of them are checked.
