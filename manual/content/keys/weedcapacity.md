---
key: WeedCapacity
summary: How many units of veins a player can store, and needs for a chemical missile.
section: veins#unloading
see_also: ["Weeder", "Storage"]
when_omitted:
  kind: value
  value: "0"
---

Each cell with fully grown veins gives 2 units, so players need about half as many cells as this value for one missile.

With `0`, nothing is stored, and veins can't charge a missile. The value is the same for all players.
