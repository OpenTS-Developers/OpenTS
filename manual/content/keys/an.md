---
key: AN
summary: Allows the projectile to be fired at targets on water and beaches.
see_also: [AG, AS, AA, "system:target-selection"]
when_omitted:
  kind: inherited
  note: The projectile's AG= value.
---

```ini title="rules.ini"
[MyShipShell]   ; a projectile that hits ships but not the shore
AG=no
AN=yes
```

`AN=` decides whether a weapon with this projectile may hit [surface targets](/systems/target-selection/#target-kinds): objects in a cell whose land type is `Water` or `Beach`, and those map cells themselves. An object on a bridge is a land target, even over water, and a submerged object is covered by [`AS`](/keys/as/) instead.

When the key is omitted, the projectile takes its [`AG`](/keys/ag/) value, so a projectile that sets neither key hits water and beach targets as it hits land targets. Across rules files, a projectile that never sets `AN=` in any file follows the `AG=` it ends up with, and one that sets `AN=` in an earlier file keeps that value whatever a later file sets for `AG=`.

A weapon that may not hit a target's kind is never fired at it, and an armed object none of whose weapons may hit a target ignores that target. Infantry that sabotages or captures a building is an exception, since it uses that building as a target without firing. [When no weapon may hit a target](/systems/target-selection/#when-no-weapon-may-hit-a-target) lists what that changes and its exceptions.

A weapon slot whose projectile may hit surface targets adds infantry, vehicles and buildings to the kinds of target the object [looks for](/systems/target-selection/#what-each-kind-of-object-considers).
