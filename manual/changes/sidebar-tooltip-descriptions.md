---
title: Add descriptions to sidebar tooltips, which now always show what something costs
category: feature
release: 0.2.0
targets:
- type: system
  id: sidebar
  effect: changed
- type: system
  id: superweapons
  effect: changed
- type: key
  id: Description
  scope: aircrafttype
  effect: added
- type: key
  id: Description
  scope: superweapontype
  effect: added
credit:
- JoyfulShush
---

You can now set a [`Description`](/keys/description/#scope-aircrafttype) for units and buildings, which appears in the tooltip of the cameo below the name and cost. Superweapons can have a [`Description`](/keys/description/#scope-superweapontype) below their name too.

The name and cost of units and buildings are now always in the tooltip. [`SidebarCameoText`](/keys/sidebarcameotext/) only changes the text on the cameo.
