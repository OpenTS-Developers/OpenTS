---
key: UseChargeDrain
summary: Lets the player turn a superweapon such as the firestorm defense on and off until its charge runs out.
section: superweapons#charge-drain-superweapons
see_also: [ChargeToDrainRatio, RechargeTime, IsPowered]
when_omitted:
  kind: value
  value: "no"
---

Set it for every superweapon with `Type=Firestorm`, or the [firestorm walls](/systems/laser-fences/) stay active forever once they are activated. Don't set it for any other type, because players could then use the superweapon again and again without waiting for it to charge.

If the superweapon is stopped by low power or a switched-off building, it turns off and loses its whole charge. Set [`IsPowered=no`](/keys/ispowered/) to prevent the loss.
