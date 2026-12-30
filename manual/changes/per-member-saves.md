---
title: Saved games of Tiberian Sun and of other OpenTS versions can't be loaded
category: internal
release: 0.1.0
breaking: true
migration:
- Finish the games that you want to continue in Tiberian Sun before you switch to OpenTS. OpenTS can't load or convert them.
targets:
- type: format
  id: save-games
  effect: changed
credit: [ZivDero]
---

Saved games have a new format and only work in the [version](/using/compatibility-and-saves/#updating-opents) of OpenTS that wrote them.

After loading, the power bar, the animation of the radar and the mouse pointer start in their normal state. The statistics of internet games are no longer restored.
