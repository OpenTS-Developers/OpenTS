---
title: Lose a sensor array's coverage while it is out of service
category: balance
release: 0.3.0
targets:
- type: key
  id: SensorArray
  effect: changed
- type: system
  id: cloaking
  effect: changed
- type: system
  id: power
  effect: changed
- type: system
  id: emp-pulse
  effect: changed
breaking: true
migration:
- To keep a `SensorArray=yes` structure sensing through an EM pulse, set `ImmuneToEMP=yes` in its `rules.ini` section.
credit:
- ZivDero
---

A `SensorArray=yes` structure now senses only while it is operational. Switching it off, an EM pulse or a power shortfall that takes it out of service ends its coverage, and coverage returns when it is operational again. Before, an array that had started sensing kept its coverage through all three, and one that opened while out of service sensed nothing until it was captured or a cloak generator finished growing its field.

The stock deployed sensor array draws no power and cannot be switched off, so only an EM pulse affects it.
