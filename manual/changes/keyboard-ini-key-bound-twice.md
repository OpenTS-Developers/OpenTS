---
title: Fix unpredictable hotkeys when KEYBOARD.INI uses the same key twice
category: fix
release: 0.2.0
targets:
- type: format
  id: keyboard-ini
  effect: changed
credit: [ZivDero]
---

If two hotkeys have the same key in [`keyboard.ini`](/formats/keyboard-ini/), the first one is now used and the later one is ignored. Before, you couldn't know which of them the key would trigger, and a Debug build stopped when it started.
