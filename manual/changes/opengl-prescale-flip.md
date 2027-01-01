---
title: Fix the picture being upside down with OpenGL
category: fix
release: 0.2.0
targets: []
credit: [EJ]
---

With [OpenGL](/keys/renderer/) and the default [`ScaleMode=PixelArt`](/keys/scalemode/), the picture was upside down whenever it was enlarged by a factor that isn't a whole number, as is usual in full screen.
