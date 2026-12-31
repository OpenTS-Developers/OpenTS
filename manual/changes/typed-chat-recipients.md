---
title: Allow players to write to all their allies, and observers to each other
category: feature
release: 0.2.0
breaking: true
targets:
- type: system
  id: chat
  effect: added
- type: command
  id: ChatToAll
  effect: added
- type: command
  id: ChatToAllies
  effect: added
- type: command
  id: fixed:multiplayer-message
  effect: changed
- type: command
  id: launch:messages
  effect: removed
- type: format
  id: keyboard-ini
  effect: changed
- type: system
  id: observers
  effect: changed
credit: [ZivDero, dkeeton, CCHyper]
---

In multiplayer, [Message to Team](/commands/chattoallies/) starts a message to all players that the sender is allied with, or from an observer to all other observers. Before, a [message](/systems/chat/) could only go to everyone or to one player.

By default, this hotkey is on Backspace, and [Message to All](/commands/chattoall/) is on Enter. If `keyboard.ini` already uses one of these keys or sets one of these hotkeys, its setting stays.

Only the intended recipients now receive a message. Messages from a computer that isn't a player or observer of the match are ignored. The option `-MESSAGES`, which allowed them, no longer exists.

dkeeton is credited for the chat of teams and observers in ts-patches that this follows, and CCHyper for the recipients and the display of one's own messages in Vinifera.
