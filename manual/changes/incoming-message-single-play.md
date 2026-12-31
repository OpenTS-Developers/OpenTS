---
title: Fix the message sound playing twice for chat messages
category: fix
release: 0.2.0
targets:
- type: key
  id: IncomingMessage
  effect: changed
credit: [ZivDero]
---

During a game, a chat message from another player played the sound in [`IncomingMessage`](/keys/incomingmessage/) twice. Now it plays once for each line.
