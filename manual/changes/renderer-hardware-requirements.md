---
title: OpenGL now needs version 4.3, and Direct3D 11 is slow on old graphics cards
category: internal
release: 0.3.0
targets:
- type: key
  id: Renderer
  effect: changed
breaking: true
migration:
- Set `Renderer=0` in `[Video]` of `sun.ini` if you have chosen Direct3D 11 or OpenGL and your graphics card is too old for it. The game then chooses a graphics interface.
credit:
- ZivDero
---

Direct3D 11 now needs a graphics card with feature level 11.0 or higher. On an older one, it uses Microsoft's software renderer, which runs on the processor and is slower. OpenGL now needs version 4.3 or higher.
