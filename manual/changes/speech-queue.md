---
title: EVA messages are played one after another instead of being skipped
category: feature
release: 0.2.0
targets:
- type: system
  id: eva-speech
  effect: added
credit: [ZivDero]
---

When several things happen at the same time, the player now hears their [EVA messages](/systems/eva-speech/#eva) one after another, with half a second between them. Before, only one message could wait, and the game skipped all others until it was played.

Up to eight messages can wait. "Mission accomplished" and "Your mission has failed" are played before all others. A message that is already playing or waiting isn't added again. If eight messages are waiting, a new one replaces the oldest of the less important ones, but never one of these two.
