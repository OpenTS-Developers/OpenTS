---
key: EngineerCaptureLevel
summary: Highest health at which an engineer gets the enter cursor over a building that it can capture, as a share of the building's Strength.
section: capture#cursor
when_omitted:
  kind: value
  value: "1"
---

This doesn't limit captures. Above this health, the player only sees the normal mouse pointer, and a click still sends the engineer in to capture the building.

If engineers should have to damage a building first, turn on the game option [Multi Engineer](/systems/capture/#multi-engineer), which works in skirmish and multiplayer. It uses [`ConditionRed`](/keys/conditionred/) as the limit.

With `1`, the enter cursor always appears, and with `0`, normally never. Buildings with [`Repairable=no`](/keys/repairable/) and most deployed vehicles show it at any health.
