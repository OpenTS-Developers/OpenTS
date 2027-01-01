---
title: Allow mods to change the look of the mission objectives, even for each side
category: feature
release: 0.2.0
targets:
- type: command
  id: fixed:dismiss-mission-restatement
  effect: removed
- type: system
  id: ui-files
  effect: changed
- type: key
  id: Brief
  effect: changed
credit:
- ZivDero
---

The screen with the [mission objectives](/systems/campaign-progression/#briefing-text) is now made with `restate.rml` in the [`ui` folder](/systems/ui-files/). The background, the buttons and the way the text appears are the same as before.

The colors of the text are in `side-gdi.rcss` and `side-nod.rcss`. With such a [style sheet for a side](/systems/ui-files/#sides), a mod can give each side its own colors, and not only on this screen.

The text now uses Arial instead of the game's own font, or Arimo from the `ui` folder if Windows has no Arial. A word that is too long for the text box is split. The wrong letters that appeared for a moment in the first line of a page are gone, and the mouse pointer no longer disappears while the text appears.

Space, Enter, Escape or a click now shows the rest of the page immediately. Before, the player had to wait until the page was complete. Enter now does the same as Space.
