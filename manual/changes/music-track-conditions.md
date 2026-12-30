---
title: Allow music tracks to be limited to several sides or to Firestorm
category: feature
release: 0.2.0
targets:
- type: key
  id: RequiredAddon
  effect: added
  scope: themes
- type: key
  id: Side
  effect: changed
  scope: themes
credit: [ZivDero, CCHyper]
---

[`Side`](/keys/side/#scope-themes) of a music track can now be a list of sides. With the new [`RequiredAddon=1`](/keys/requiredaddon-campaign/#scope-themes), a track is only in the playlist while Firestorm is running.

CCHyper wrote the `RequiredAddon` of Vinifera, which checks whether the expansion is installed, not whether it is running.
