---
title: New math functions change some calculations, which affects saves, recordings and network games
category: internal
release: 0.1.0
breaking: true
targets: []
credit: [ZivDero]
---

The game now calculates angles and square roots with the standard functions of the C library instead of its own tables. The results can be slightly different, so recordings and saved games from an earlier build may go on differently, and all players in a network game need the same version of OpenTS.
