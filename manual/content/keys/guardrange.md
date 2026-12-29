---
key: GuardRange
summary: How far a unit or building looks for enemies while it guards, in cells.
section: [target-selection#guarding, target-selection#area-guard]
when_omitted:
  kind: value
  value: "0"
  note: "The `Range` of the weapon is used."
---

On `Guard`, set it one higher than the distance that you want for targets on the ground, and to at least `2`. With `8`, units find targets on the ground up to 7 cells away, and targets in the air up to 8. Enemies farther away are ignored, even if the weapon can reach them.

On infantry and buildings, don't set it above the `Range` of the weapon. On `Guard`, they could choose an enemy that is out of range and not fire, even if another one is in range.

For [walls and firestorm walls](/systems/walls-and-gates/#filling-gaps), it sets the maximum distance between sections for the game to fill the gap. For [laser fence posts](/systems/walls-and-gates/#laser-fences), it sets the maximum distance to the next post.
