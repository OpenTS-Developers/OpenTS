---
title: Fix crashes and out-of-sync matches caused by the marker of move orders
category: fix
release: 0.3.0
targets:
- type: key
  id: MoveFlash
  effect: changed
- type: key
  id: YSortAdjust
  effect: changed
credit:
- ZivDero
---

The [marker](/keys/moveflash/) at the destination of a move order was a normal animation. In multiplayer, the match could go out of sync if the marker had random settings, and each move order set its [`YSortAdjust`](/keys/ysortadjust/) to `-5000` on the computer of the player who gave the order. In missions and skirmishes, the marker could also change what happened in the game.

Now only the player who gives the order gets the marker, and it doesn't affect the game. It does no damage, for example, and leaves no scorch marks or other animations. Its `YSortAdjust` no longer changes. A marker on the ground layer is drawn behind everything else on this layer.

If `MoveFlash` is missing or `none`, a move order no longer crashes the game, and there is no marker.
