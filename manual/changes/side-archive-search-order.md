---
title: Files in a side's archives replace the game's files during a match
category: feature
release: 0.2.0
breaking: true
migration:
- 'Move your copy of a file from one of the game''s own archives, such as `CONQUER.MIX` or `LOCAL.MIX`, into an `ECACHE` archive if a side archive has the same file. Otherwise, the copy in the side archive is used during a match.'
targets:
- type: format
  id: mix
  effect: changed
- type: system
  id: ui-files
  effect: changed
credit: [ZivDero]
---

During a match, the [archives of the player's side](/formats/mix/#side-archives) are now searched right after the `PATCH`, `PCACHE`, `EXPAND` and `ECACHE` archives. If a side has its own copy of a file, it replaces the one in the game's own archives and in the theater's archives. Before, the side archives were searched after all archives that are loaded at startup. After the match, they are searched last again.
