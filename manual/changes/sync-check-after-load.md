---
title: Check for a divergence sooner after a multiplayer load
category: fix
release: 0.3.0
targets:
- type: system
  id: out-of-sync-recovery
  effect: changed
credit:
- EJ
---

After a load, a network game waited too long before it compared the machines' checksums again. The wait was 256 frames plus the frame number of the save, so a match loaded at frame 10,000 ran 10,256 frames unchecked. The wait is now 256 frames, as it is at the start of a match.
