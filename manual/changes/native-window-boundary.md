---
title: Ports to other systems can give the renderer their own window
category: internal
release: 0.2.0
targets: []
credit: [Krisztiaan]
---

This only concerns the source code. The code that shows the picture no longer asks the Win32 window for its data. It now gets the native window handle, the size of the drawing area in physical pixels and the refresh rate of the display from the application. A port to another window system can pass the values of its own window.
