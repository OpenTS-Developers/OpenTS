---
title: Allow mods to sort their files into folders, by default INI, MIX and Maps
category: feature
release: 0.2.0
breaking: true
migration:
- Set `SearchPaths=.` in `[Paths]` of `opents.ini`, or rename the folders, if `INI`, `MIX` or `Maps` contain files that the game shouldn't load.
targets:
- type: format
  id: opents-ini
  effect: added
credit: [ZivDero]
---

The game now also looks for files in the folders `INI`, `MIX` and `Maps`. To use others, list them in `SearchPaths` in `[Paths]` of [`opents.ini`](/formats/opents-ini/#folders).

Campaign files, map packs, loose multiplayer maps, and the archives with maps and movies are now collected from all of these folders. Before, the game stopped at the first folder that had one. If the same file name is in several folders, the one from the [first folder](/formats/opents-ini/#the-order-files-are-searched-for-in) is used. `PATCH.MIX` and `EXPAND??.MIX` can be in any of the folders too, not only in the game's own folder. They still can't be inside another archive.

The game now only writes and deletes the player's options, the hotkeys, the hall of fame and saved random maps in the [user folder](/using/command-line/#user-directory), or in its own folder if there is none. Before, it used the copy that it had found, so it could overwrite a file that came with a mod, or delete it when the player reset the hotkeys.

The intro movie now only plays the first time. To do this, the game saves [`PlayIntro=no`](/keys/playintro/) in the `[Intro]` section of `sun.ini` or of the settings file specified in `opents.ini`. Before, saving it failed, and the intro played at every start.
