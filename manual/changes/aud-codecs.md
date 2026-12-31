---
title: Fix noise from AUD files with Westwood compression
category: fix
release: 0.2.0
targets:
- type: format
  id: aud
  effect: changed
credit: [ZivDero]
---

`.AUD` files with [Westwood compression](/formats/aud/#westwood-compression) were played as noise, and now sound right. Files with a [compression code](/formats/aud/#compression) that the game doesn't know were played as noise too. Now they aren't played.
