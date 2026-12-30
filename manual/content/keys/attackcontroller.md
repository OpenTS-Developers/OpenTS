---
key: AttackController
summary: Whether an aircraft hovers or strafes when it attacks.
section: aircraft-operations#attacking
see_also: [Salvo, CurleyShuffle]
when_omitted:
  kind: value
  value: "Auto"
---

Before you set `Hover` or `Shuffle`, check the weapon:

- Its [`Range`](/keys/range/#scope-weapontype) has to be above `2`, or the aircraft never fires.
- Its projectile needs a [`ROT`](/keys/rot/#scope-bullettype) of at least `1` or [`Inviso=yes`](/keys/inviso/). Any other projectile falls down below the aircraft instead of flying to the target.

`Strafe` doesn't turn missiles into bombs: homing projectiles still fly to the target.

With `Shuffle`, the aircraft also flies to a new position when the target moves to the side or out of range. It then loses the rest of the salvo.
