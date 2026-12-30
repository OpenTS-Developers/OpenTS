---
title: Fix EVA announcing the loss of hunter-seekers and other insignificant units
category: fix
release: 0.2.0
targets:
- type: key
  id: Insignificant
  effect: changed
- type: command
  id: CenterOnRadarEvent
  effect: changed
credit:
- ZivDero
- Iran
---

When one of the player's units with [`Insignificant=yes`](/keys/insignificant/) is destroyed, EVA no longer says "Unit lost", and the hotkey [Goto Radar Event](/commands/centeronradarevent/) no longer moves the view there. Before, this happened after every launch of a hunter-seeker.
