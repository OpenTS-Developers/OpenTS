---
key: ScreenHeight
summary: Height of the game's picture, in pixels.
section: game-options#display-options
see_also: [ScreenWidth, WindowHeight, Fullscreen]
when_omitted:
  kind: computed
  note: "The height from the command line, or `480`."
---

Always set it together with [`ScreenWidth`](/keys/screenwidth/). If one of them is missing, the game normally ignores the other one and uses 640 × 480.
