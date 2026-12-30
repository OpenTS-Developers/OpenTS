---
title: Titles of music tracks are no longer case-sensitive in map files
category: fix
release: 0.2.0
targets:
- type: key
  id: Theme
  effect: changed
credit: [ZivDero, CCHyper]
---

If [`Theme`](/keys/theme/) in a map isn't the ID of a track, the game looks for a track with this text in its title. This was case-sensitive, and now it isn't, as was already true for the ID.

CCHyper is credited for the fix in Vinifera, which this one is based on.
