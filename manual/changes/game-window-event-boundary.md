---
title: Ports to other systems can pass window events to the game
category: internal
release: 0.2.0
targets: []
credit: [Krisztiaan]
---

This only concerns the source code. A port to another window system can now call the functions for redrawing, for releasing the right mouse button and for the mouse wheel from its own event loop. It can also tell the game when the refresh rate of the display changes. The controls and the picture are the same as before.
