---
title: Language rules load as ordinary editable INI
category: fix
release: 0.3.0
targets:
- type: format
  id: multiplayer-rules
  effect: changed
- type: format
  id: opents-ini
  effect: changed
credit:
- Derflammenwerfer
---

Editing `LANGRULE.INI` used to stop the game from starting unless the file's `[Digest]` section was regenerated to match, because the language rules were the one rules layer still checked against its digest. `LANGFS.INI` already loaded as an ordinary loose INI file without a `[Digest]` section, so I've simply changed `LANGRULE.INI` to load the same way.
