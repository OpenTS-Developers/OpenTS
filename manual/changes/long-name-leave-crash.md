---
title: Fix a crash when a player with a long name leaves the match
category: fix
release: 0.3.0
targets:
- type: system
  id: leaving-a-match
  effect: changed
credit:
- ZivDero
---

The other players' games could crash if the name had about 60 bytes or more. In names with letters such as Cyrillic, which take two bytes each, about 30 letters were enough.
