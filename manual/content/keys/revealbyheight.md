---
key: RevealByHeight
summary: Prevents units and buildings from seeing ground that is much higher than they are.
section: map-visibility#height
see_also: [Sight]
when_omitted:
  kind: value
  value: "yes"
---

With `no`, units and buildings see everything within their [`Sight`](/keys/sight/). They still see farther when they are higher up, because that is set with [`LeptonsPerSightIncrease`](/keys/leptonspersightincrease/).
