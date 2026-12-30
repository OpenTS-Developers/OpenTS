---
title: Fix Center Base ignoring some Construction Yards
category: fix
release: 0.2.0
targets:
- type: command
  id: CenterBase
  effect: changed
credit: [ZivDero]
---

The [Center Base](/commands/centerbase/) hotkey only found the Construction Yard that the MCV in [`BaseUnit`](/keys/baseunit/) deploys into. In a base with another one, it could move the view to some other building. Now it finds all buildings in [`BuildConst`](/keys/buildconst/) and prefers the primary one.
