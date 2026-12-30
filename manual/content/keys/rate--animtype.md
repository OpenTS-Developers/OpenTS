---
key: Rate
scope: animtype
label: Animations
summary: How fast the animation plays, in frames per 900 game frames.
section: animations#speed
when_omitted:
  kind: value
  value: "900"
  note: One frame of the animation per game frame.
---

The game calculates from it how long each frame of the animation is shown:

```text
game frames = 900 / Rate, rounded down
```

So all values from `451` to `900` are equally fast, and so are those from `301` to `450`.

With `0` or a value above `900`, the animation stays on its first frame and never ends. For a still picture on a building, `0` can be useful.
