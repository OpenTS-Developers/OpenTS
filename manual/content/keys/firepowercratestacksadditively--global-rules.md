---
key: FirepowerCrateStacksAdditively
scope: global-rules
label: Global setting
summary: Makes firepower crates add their number to the multiplier of a unit or building instead of multiplying it.
section: crates#armor-speed-and-firepower
see_also: [FirepowerCrateStacks, ArmorCrateStacksAdditively]
when_omitted:
  kind: value
  value: "no"
---

It also changes the first crate, so set a new number for `Firepower` in [`[Powerups]`](/formats/powerups/) with it. Several crates only work with [`FirepowerCrateStacks=yes`](/keys/firepowercratestacks/).
