---
key: HoverBob
summary: Time that hover and levitating units take to bob up and down once, in minutes at 15 fps.
section: locomotors#hover-height
see_also: [HoverHeight, HoverDampen]
when_omitted:
  kind: value
  value: "30"
---

:::danger
Set it to `0.0012` or more, which is about one frame. With `0` or a value very close to it, the game crashes as soon as there is a hover or levitating unit on the map.
:::

Half of the units take 1.1 times as long, so that a group doesn't bob in step.
