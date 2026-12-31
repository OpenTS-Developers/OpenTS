---
title: Fix missing tiles when their file names are long
category: fix
release: 0.2.0
targets:
- type: key
  id: FileName
  effect: changed
credit: [ZivDero]
---

If the [`FileName`](/keys/filename/) of a tile set had eight or more characters, or seven for tiles with [variants](/formats/theater-control/#variants), the name was cut off and the tiles could be missing. Now it can have up to 63 characters.
