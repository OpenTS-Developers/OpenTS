---
key: ScreenWidth
summary: Width of the game's picture, in pixels.
section: game-options#display-options
see_also: [ScreenHeight, WindowWidth, Fullscreen]
when_omitted:
  kind: computed
  note: "The width from the command line, or `640`."
---

Always set it together with [`ScreenHeight`](/keys/screenheight/). If one of them is missing, the game normally ignores the other one and uses 640 × 480.

A resolution on the [command line](/using/command-line/#resolution) only works while these lines are missing. The game adds them the first time it saves the options.
