---
title: OpenTS now uses UTF-8 for text, player names and INI files and requires Windows 10 version 1903 or later
category: feature
release: 0.2.0
targets:
- type: format
  id: ini-syntax
  effect: changed
credit:
- ZivDero
---

Texts of the game, INI files, typed text, player names and chat are now UTF-8. The original fonts only contain Western European letters and symbols, and show `?` for all others. So `é` and `œ` work, but Cyrillic and Greek don't.

Old maps and mods keep their accented letters, because lines that aren't valid UTF-8 are [read as Windows-1252](/formats/ini-syntax/#encoding). A digest that was calculated from such a file is still valid. The game itself saves INI files as UTF-8 without a byte order mark.

A player name can have up to 63 bytes. An accented letter needs two bytes.

Accented letters in the sidebar and in the credits were shown as wrong characters. The copyright on the title screen and the first line of the help for the command line contained `Â©` instead of `©`. Both are fixed.

OpenTS now only supports Windows 10 version 1903 or later. Older versions don't let a program use UTF-8 for all of its text.
