---
key: ScaleMode
summary: "How the picture looks when it is scaled to the size of the display or window: sharp or smooth."
section: game-options#scaling
when_omitted:
  kind: value
  value: PixelArt
---

| Value | Result |
| --- | --- |
| `PixelArt` | Sharp, and all pixels look equally large |
| `Nearest` | Sharp, but some pixels are larger than others, unless the picture is enlarged to 2, 3 or more times its size |
| `Linear` | Smooth, but blurred |

If the picture is made smaller, `PixelArt` looks the same as `Linear`.
