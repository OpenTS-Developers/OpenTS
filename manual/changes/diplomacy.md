---
title: A diplomacy panel replaces the list of players in the radar
category: feature
release: 0.2.0
targets:
- type: system
  id: diplomacy
  effect: added
- type: command
  id: Diplomacy
  effect: added
- type: command
  id: ToggleRadar
  effect: removed
- type: command
  id: fixed:map-zoom
  effect: removed
- type: system
  id: chat
  effect: changed
breaking: true
credit:
- ZivDero
---

The new hotkey [Diplomacy](/commands/diplomacy/) opens a [panel](/systems/chat/#diplomacy-panel) with all players while the game goes on. It shows their kills and alliances, and in a network game also shared control, latency, and for whom the game has to wait. Players can check boxes to change alliances and shared control, to choose who gets their messages, and to mute others.

The radar no longer shows the list of players with their kills. A key for `ToggleRadar` in `keyboard.ini` now opens the panel. Tab, which switched to the list before, now only closes the panel, unless `keyboard.ini` uses it for a hotkey.
