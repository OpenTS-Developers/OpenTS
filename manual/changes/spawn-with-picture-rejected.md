---
title: The game no longer starts with both -SPAWN and a map picture option
category: fix
release: 0.3.0
targets:
- type: command
  id: launch:spawn
  effect: changed
credit: [ZivDero]
---

When `-SPAWN` was combined with an option for [map pictures](/formats/picture-ini/), the game drew the picture and ignored `spawn.ini`. Now it does neither, writes the reason to the debug log and the Command Prompt, and exits with the code `1`.
