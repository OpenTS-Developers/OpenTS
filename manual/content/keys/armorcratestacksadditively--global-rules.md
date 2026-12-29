---
key: ArmorCrateStacksAdditively
scope: global-rules
label: Global setting
summary: Makes armor crates add their number to the multiplier of a unit or building instead of multiplying it.
section: crates#armor-speed-and-firepower
see_also: [ArmorCrateStacks, FirepowerCrateStacksAdditively]
when_omitted:
  kind: value
  value: "no"
---

It also changes the first crate, so set a new number for `Armor` in [`[Powerups]`](/formats/powerups/) with it. Several crates only work with [`ArmorCrateStacks=yes`](/keys/armorcratestacks/).
