---
title: Draw tall building art without crashing
category: fix
release: 0.3.0
targets: []
credit: [ZivDero]
---

A building narrower than six cells whose art reaches above or beside the shared building depth shape, `BUILDNGZ.SHP`, could crash the game while drawing. Those pixels now draw at the building's base depth.
