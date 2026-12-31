---
title: Direct3D, Vulkan or OpenGL replaces DirectDraw, with borderless fullscreen, a window mode and scaling
category: feature
release: 0.1.0
breaking: true
targets:
- type: key
  id: Fullscreen
  effect: added
- type: key
  id: WindowWidth
  effect: added
- type: key
  id: WindowHeight
  effect: added
- type: key
  id: ScaleMode
  effect: added
- type: key
  id: IntegerScaling
  effect: added
- type: key
  id: VSync
  effect: added
- type: key
  id: Renderer
  effect: added
- type: key
  id: CursorScale
  effect: added
- type: key
  id: VideoBackBuffer
  effect: removed
- type: key
  id: AllowHiResModes
  effect: removed
- type: key
  id: AllowModeToggle
  effect: removed
- type: command
  id: launch:high-color
  effect: removed
credit: [ZivDero]
---

The game now shows its picture with the graphics library bgfx. [Fullscreen](/systems/game-options/#window) is a window without a border, and the game [scales](/systems/game-options/#scaling) its picture to this window instead of changing the resolution of the desktop. The mouse pointer is now a system cursor with the artwork of the game.

The display options list resolutions from 640 × 400 to 4096 × 4096. These settings and options are removed:

- `AllowHiResModes`, `AllowModeToggle` and `VideoBackBuffer` in `sun.ini`
- the cheats `HIRES` and `TOGGLE`
- the launch option `-16`

To set the size of the window, use [`Fullscreen`](/keys/fullscreen/), [`WindowWidth`](/keys/windowwidth/) and [`WindowHeight`](/keys/windowheight/) in `sun.ini`.
