---
title: Firestorm no longer needs EXPAND01.MIX, only its rules file
category: fix
release: 0.2.0
targets:
- type: format
  id: rules-registries
  effect: changed
breaking: true
migration:
- Remove or rename `firestrm.ini`, or the file set as `RulesExpansion` in `[Files]` of `opents.ini`, if your mod should run without Firestorm.
- Make sure that the game finds `SOUNDS01.MIX` if your mod should run with Firestorm.
credit:
- ZivDero
---

The game now considers Firestorm installed if it finds the rules file of Firestorm. This is `firestrm.ini`, unless another file is set as `RulesExpansion` in `[Files]` of [`opents.ini`](/formats/opents-ini/#the-files-it-reads). It can be a loose file in any folder that the game searches, or in `PATCH.MIX`, `PCACHE.MIX`, or an `EXPANDnn.MIX` or `ECACHEnn.MIX` archive.

Before, `EXPAND01.MIX` was needed too. A mod with the files of Firestorm in other archives or under other names was played without Firestorm: the menu didn't offer it, and the game didn't read its rules, sounds or side archives.
