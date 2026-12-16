---
title: A sell order that changes nothing plays no click sound
category: fix
release: 0.3.0
targets:
- type: key
  id: GenericClick
  effect: changed
credit:
- JoyfulShush
---

A sell order for a structure that was already being sold still played the sell click sound, although the order changed nothing. It now plays no sound.
