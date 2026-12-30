---
key: MinZVel
scope: animtype
label: Animations
summary: "Lowest speed at which debris is thrown up, in leptons per frame. For a meteor, set a negative number: the lower it is, the faster it falls."
section: debris#debris-animations
see_also: ["MaxXYVel", "Bouncer", "IsMeteor"]
when_omitted:
  kind: value
  value: "3.5"
---

The actual speed of debris is random and can be much higher: with `20`, it is from 20 to 34. To throw it higher, set a higher value here, because [`MaxZVel`](/keys/maxzvel/) has no effect on animations.

:::danger
Don't set a value between `3.5` and `5.5`, such as `4` or `5`, or the game crashes when the debris appears.
:::

The slower a meteor falls, the farther it lands from its target.
