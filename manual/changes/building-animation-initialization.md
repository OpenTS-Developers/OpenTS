---
title: Fix random data in the checksums that network games compare
category: fix
release: 0.1.0
targets: []
credit: [ZivDero, AlexB]
---

One part of the animation settings of each building type wasn't set, so it contained whatever was in the memory before. This was included in the [checksum](/systems/network-synchronization/#checksums) that the computers of the players compare. Now this part is always `0`.
