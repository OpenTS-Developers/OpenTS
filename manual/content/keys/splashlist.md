---
key: SplashList
summary: Splash animations for explosions on water and for things that fall into it.
section: warheads#explosion-animations
see_also: ["Wake", "Conventional", "IsMeteor"]
when_omitted:
  kind: value
  value: ""
---

Explosions only use this list if their warhead has [`Conventional=yes`](/keys/conventional/). Debris and infantry that fall into water always use the first animation, and meteors and ion cannon strikes use the last one.

:::danger
Set at least one animation, or the game crashes when debris, a meteor or infantry falls into water or an ion cannon strikes it.
:::
