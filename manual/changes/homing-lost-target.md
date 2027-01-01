---
title: Fix homing projectiles disappearing when they lose their target
category: fix
release: 0.3.0
targets: []
credit: [ZivDero]
---

A [homing projectile](/systems/projectile-flight/#homing-projectiles) loses its target when the target is destroyed or captured, or when it cloaks or enters a transport or building. It was then moved to the corner of the map, so its explosion did no damage. Now it explodes where it is.
