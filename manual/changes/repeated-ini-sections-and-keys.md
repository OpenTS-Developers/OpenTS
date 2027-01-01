---
title: Fix lost settings when a section appears twice in an INI file
category: fix
release: 0.2.0
targets:
- type: format
  id: ini-syntax
  effect: changed
credit: [ZivDero]
---

If a section appears twice in the same file, the game now [reads both as one](/formats/ini-syntax/#repeats-and-later-files). Before, the settings from one of them were lost. This happened to one of the two settings of `[HMEC]` in the original mission `nod10a`.

If a setting appears twice in a section, the later value is used, and the setting moves to the end of the section. This was already the case when a later file replaced a setting. In a numbered list such as `[VehicleTypes]`, only one of the two entries is left, so all entries after the first one move up by one.

A Debug build stopped with an assertion in both cases. Now it continues, and the debug log shows the file, the section and the repeated setting.
