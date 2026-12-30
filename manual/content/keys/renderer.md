---
key: Renderer
summary: Graphics interface that the game uses, such as Direct3D 11.
section: game-options#renderer
when_omitted:
  kind: value
  value: "0"
  note: Automatic.
---

Use `0`, unless there are problems with the graphics driver:

| Value | Graphics interface |
| --- | --- |
| `0` | Automatic |
| `1` | Direct3D 11 |
| `2` | Direct3D 12 |
| `3` | Vulkan |
| `4` | OpenGL, version 4.3 or higher |

If the chosen one doesn't work on the computer, the game normally uses another one without a message. To see which one is used, look for `Video: renderer is` in the [debug log](/using/debug-logging/).

On an old graphics card without feature level 11.0, Direct3D 11 is slow, because the processor does the work.
