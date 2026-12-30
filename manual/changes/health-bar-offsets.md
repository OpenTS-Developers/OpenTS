---
title: Add settings for the position of health bars to ui.ini
category: feature
release: 0.3.0
targets:
- type: key
  id: InfantryHealthBarPos
  effect: added
- type: key
  id: UnitHealthBarPos
  effect: added
- type: format
  id: ui-ini
  effect: changed
credit:
- JoyfulShush
- CCHyper
---

[`InfantryHealthBarPos`](/keys/infantryhealthbarpos/) and [`UnitHealthBarPos`](/keys/unithealthbarpos/) in `[Ingame]` of [`ui.ini`](/formats/ui-ini/) move the [health bars](/systems/band-selection/#health-bars) of infantry, and of vehicles and aircraft. Each has a horizontal and a vertical offset in pixels. The defaults are the original positions.

Vinifera has the same settings, but with the vertical offset first. Swap the two numbers in a file that was made for Vinifera.

CCHyper wrote the version for Vinifera that this is based on.
