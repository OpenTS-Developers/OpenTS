---
key: AS
summary: Allows the projectile to be fired at submerged targets.
see_also: [AN, AG, AA, Underwater, "system:target-selection"]
when_omitted:
  kind: value
  value: "no"
---

```ini title="rules.ini"
[MyDepthCharge]   ; a projectile that hits only submarines
AG=no
AN=no
AS=yes
```

`AS=yes` lets a weapon with this projectile hit [submerged targets](/systems/target-selection/#target-kinds). A target is submerged while its type sets [`Underwater=yes`](/keys/underwater/), it is not in the air, and it is not fully uncloaked. A submerged target is neither a surface nor a land target, so [`AN`](/keys/an/) and [`AG`](/keys/ag/) do not cover it.

The kind decides only whether the weapon may hit the target. A cloaked submarine is still hidden from a house that does not sense its cell, and a weapon cannot fire at a hidden target even with `AS=yes`. An `AS=yes` projectile already in flight keeps its target when an `Underwater=yes` object starts or finishes cloaking; any other projectile loses it ([cloaking](/systems/cloaking/)).

A weapon slot whose projectile is `AS=yes` adds infantry, vehicles and buildings to the kinds of target the object [looks for](/systems/target-selection/#what-each-kind-of-object-considers).
