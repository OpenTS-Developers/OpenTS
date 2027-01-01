---
title: Fix Crosses Vertical Line on cells where two lines cross
category: fix
release: 0.3.0
targets:
- type: event
  id: TEVENT_CROSS_VERTICAL
  effect: changed
- type: system
  id: trigger-springing
  effect: changed
credit:
- JoyfulShush
---

When infantry or a vehicle moved onto a cell where a horizontal and a vertical line cross, usually only [Crosses Horizontal Line](/mapping/events/tevent-cross-horizontal/) happened. Now [Crosses Vertical Line](/mapping/events/tevent-cross-vertical/) happens there too.
