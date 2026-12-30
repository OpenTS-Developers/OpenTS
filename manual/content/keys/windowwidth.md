---
key: WindowWidth
summary: Width of the game window, in pixels, without its border.
section: game-options#window
when_omitted:
  kind: value
  value: "-1"
  note: "The same as `ScreenWidth`."
---

Only used with [`Fullscreen=no`](/keys/fullscreen/) or [`-WIN`](/using/command-line/#windowed). Resizing the window with the mouse doesn't change this setting, so the window has its old size again at the next start.
