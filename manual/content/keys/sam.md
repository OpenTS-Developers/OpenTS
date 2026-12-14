---
key: SAM
summary: Gives a defense an anti-aircraft attack routine that keeps only airborne targets.
see_also: [AA, Powered, "system:power", "system:target-selection"]
when_omitted:
  kind: value
  value: "no"
---

`SAM=yes` replaces a defense's ordinary attack behavior with an anti-aircraft routine that engages only aircraft in flight.

No structure in the stock rules sets this key; the Nod SAM site is an ordinary defense with an [`AA=yes`](/keys/aa/) weapon. Leave the key off unless you want both weapon slots fired as one volley. A structure without it also engages jumpjet infantry in flight, which this routine drops because they are not aircraft, and chooses between its weapons by what each may hit.

The structure never keeps a target that is not in the air. It drops such a target on its next update, whether [target selection](/systems/target-selection/), retaliation or a player's attack order supplied it. Range and whether the weapon could hit are not considered at this step.

On the attack mission the structure alternates between two states, and checks its state on every frame:

1. **Tracking.** While its type is `Powered=yes` with drain and its house is short of power, the structure waits in this state; [Defenses](/systems/power/#defenses) covers that test. If the target is not an aircraft above the ground, the structure drops it and returns to guard. Otherwise it turns toward the target, and switches to firing once it faces within 45 degrees of it.
2. **Firing.** The structure checks the target again the same way, then asks whether its first weapon slot can fire:
   - If the structure is switched off or stunned by an [EM pulse](/systems/emp-pulse/), or the target is illegal, cannot be hit by that weapon, or is out of range, the structure drops the target and returns to tracking.
   - If the structure has a turret that does not face the target closely enough, it returns to tracking and keeps the target. A turret must face within 11.25 degrees of the target, or exactly at it for a voxel turret. A structure without a turret is not tested for facing here.
   - If the weapon is refused for any other reason, such as reloading, the structure stays in this state and tries again on the next frame.
   - If the shot is clear, the structure fires its first weapon slot, then its second slot if that weapon may hit the target, and returns to tracking.

Tracking turns the turret only when it faces more than 45 degrees away from the target, and firing needs a much closer facing. A turreted structure whose target lies between the two limits therefore neither turns toward the target nor fires at it. This lasts until the target moves within the firing limit, which lets the structure fire, or more than 45 degrees away, which makes tracking turn the turret onto it again.

Only the first weapon decides whether the volley can fire. The second weapon fires in the same volley if it may hit the target, without a separate range or reload check. The last weapon fired sets the reload time.

The [range check on each update](/systems/target-selection/#weapon-range) skips aircraft in flight. The firing check still drops an aircraft outside the first weapon's range, even if the second weapon could reach it.

:::caution[The flag does not make the weapon anti-air]
Set [`AA=yes`](/keys/aa/) on the first weapon's projectile. Without it, the first slot cannot hit an aircraft in flight, so the structure drops every target and never fires, even when the second weapon has `AA=yes`.
:::
