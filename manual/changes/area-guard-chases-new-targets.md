---
title: Fix guarding units going back between two targets
category: fix
release: 0.2.0
targets: []
credit: [ZivDero, JoyfulShush]
---

Units that [guard another unit or a building](/systems/target-selection/#area-guard) went back to it after each target, even if the next one was already in range. Now they go directly to the next target. They still return if they get too far away.

JoyfulShush wrote the Vinifera fix that this is based on.
