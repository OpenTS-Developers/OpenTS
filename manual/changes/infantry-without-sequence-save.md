---
title: Fix games that can't be saved if an infantry type has no Sequence
category: fix
release: 0.2.0
targets:
- type: key
  id: Sequence
  effect: changed
credit: [ZivDero]
---

Saving failed with an error message if a type in `[InfantryTypes]` had no [`Sequence`](/keys/sequence/) in `art.ini`, for example because its sections were commented out. Now the game can be saved, and the type has no animations.
