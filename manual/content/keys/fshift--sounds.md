---
key: FShift
scope: sounds
label: Sounds
summary: Changes the pitch at random each time the sound is played, in percent.
section: sound-effects#several-samples
see_also: [VShift]
when_omitted:
  kind: value
  value: "0"
---

One number works in both directions: with `FShift=5`, the pitch is up to 5% lower or higher. Two numbers set the lowest and the highest change, such as `FShift=0 10`. To always change it by the same amount, write the number twice.

A change of `-50` is half the pitch and `100` is twice the pitch. More isn't possible. A higher pitch also makes the sound faster and shorter.

Use whole numbers only. `FShift=0.5` changes the pitch by up to these limits.
