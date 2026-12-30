---
title: Tooltips on the sidebar appear faster and beside the cameo
category: feature
release: 0.2.0
targets:
- type: key
  id: ToolTips
  effect: changed
credit:
- ZivDero
---

When a tooltip is visible and the mouse pointer moves to another cameo or button, the next tooltip now appears immediately. Before, each one took half a second. A tooltip also stays visible while the pointer moves within the same cameo or button. After a click, or after 10 seconds, it disappears until the pointer has left the cameo or button.

The tooltip is now beside the cameo or button, on the side that faces the middle of the screen. Before, it was below the pointer and covered the next cameo. Tooltips on the map appear at the same time and place as before.

Long texts are now wrapped at a fixed width instead of the width of the sidebar. A mod can change it in [`gametip.rcss`](/systems/ui-files/#tooltips).
