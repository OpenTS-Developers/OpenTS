---
title: Add hotkeys to build the last unit or building again
category: feature
release: 0.2.0
targets:
- type: command
  id: RepeatLastBuilding
  effect: added
- type: command
  id: RepeatLastInfantry
  effect: added
- type: command
  id: RepeatLastUnit
  effect: added
- type: command
  id: RepeatLastAircraft
  effect: added
credit: [ZivDero, CCHyper, dkeeton]
---

Four new hotkeys order another copy of the last [building](/commands/repeatlastbuilding/), [infantry unit](/commands/repeatlastinfantry/), [vehicle](/commands/repeatlastunit/) or [aircraft](/commands/repeatlastaircraft/) that the player has built, as long as its cameo is still on the sidebar. Units are added to the build queue, like with a click on the cameo. A building can't be ordered while another one from the same queue is being built, on hold or waiting to be placed. The hotkeys have no default keys.

CCHyper is credited for the Vinifera hotkeys that this follows, and dkeeton for the hotkey for buildings in ts-patches.
