---
title: Explode a homing shot that lost its target where it is
category: fix
release: 0.3.0
targets: []
credit: [ZivDero]
---

A homing projectile that loses its target in the air now explodes where it is. It used to be moved to the corner of the map first, so its blast damaged nothing and the shot seemed to vanish. A projectile loses its target when the target is destroyed, captured, enters a transport or a structure, or starts cloaking. A target other than a structure also loses its projectiles when it finishes cloaking.
