---
title: Sensor arrays no longer work while they are disabled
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
- Set `ImmuneToEMP=yes` in `rules.ini` on each building with `SensorArray=yes` that should still work during an EMP.
credit:
- ZivDero
---

A building with [`SensorArray=yes`](/keys/sensorarray/) now has no [sensor coverage](/systems/cloaking/#sensor-coverage) while it is switched off, disabled by an EMP, or stopped by low power. Afterward, the coverage comes back. Before, a sensor array that had started to work was never stopped by any of these. One that was deployed while it was disabled didn't work until it was captured or the field of a cloak generator had finished growing.

The original sensor array uses no power and can't be switched off, so only an EMP affects it.
