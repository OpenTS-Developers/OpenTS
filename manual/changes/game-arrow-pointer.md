---
title: The mouse pointer in the menus is now a green arrow
category: feature
release: 0.2.0
targets:
- type: key
  id: SystemCursor
  effect: added
- type: key
  id: CursorScale
  effect: changed
- type: system
  id: ui-files
  effect: changed
credit:
- ZivDero
---

In menus and dialogs, the mouse pointer is now the green arrow of the game, and gets larger together with the cursors of the battlefield. Before, it was a black and white arrow that always had the same size.

A mod can replace the arrow with its own [`cursor.png`](/systems/ui-files/#mouse-pointer). To see the Windows pointer instead, players can turn it on in the display options or set [`SystemCursor=yes`](/keys/systemcursor/).
