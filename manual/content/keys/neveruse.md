---
key: NeverUse
summary: Keeps an object from choosing or firing the weapon from its weapon slots, while the weapon's range still widens how far its owner scans.
see_also: [Primary, Secondary, GuardRange, "system:target-selection"]
when_omitted:
  kind: value
  value: "no"
---

```ini title="rules.ini"
[MYDOG]               ; example InfantryType with a short-range bite
Primary=MyBite
Secondary=MyScanner

[MyScanner]           ; example WeaponType that is never fired
Range=5
NeverUse=yes
```

No object chooses or fires a `NeverUse=yes` weapon from either weapon slot. The weapon also may hit nothing, so it never lets its owner attack a [target kind](/systems/target-selection/#target-kinds) that its other weapon may not hit. An object whose only weapons are `NeverUse=yes` ignores every target, except where it [uses a target without firing](/systems/target-selection/#when-no-weapon-may-hit-a-target), as a hunter seeker or a capturing infantry does.

`NeverUse=` does not stop a weapon that the game launches directly, outside normal firing:

- a splitting projectile still releases its [`AirburstWeapon`](/keys/airburstweapon/);
- an [EM Pulse Cannon](/systems/emp-pulse/#em-pulse-cannon-superweapon) still fires its first weapon when its superweapon launches;
- a mobile EMP vehicle still fires `MobileEMPulseWeapon` when it [deploys with a full charge](/systems/emp-pulse/#firing-a-pulse);
- a one-time missile [superweapon](/systems/superweapons/) and the [Nuke strike](/mapping/actions/taction-multi-missile/) and [Chem-missile strike](/mapping/actions/taction-chem-missile/) trigger actions still launch `MultiLauncher` or `ChemLauncher`.

The weapon still counts toward its owner being armed under the [rule for targets no weapon may hit](/systems/target-selection/#when-no-weapon-may-hit-a-target), so the owner ignores such targets. Its projectile adds no target kinds to what the owner [looks for](/systems/target-selection/#what-each-kind-of-object-considers).

The weapon's warhead plays no part in [target scans](/systems/target-selection/#why-a-candidate-is-rejected). A [`Webby=yes`](/keys/webby/) warhead on it does not make its owner skip webbed infantry, and it does not make its owner look more dangerous to an object rating it as a target.

The weapon's [`Range`](/keys/range/#scope-weapontype) still counts wherever the longer of the object's two weapon ranges is used. For an object without [`GuardRange`](/keys/guardrange/), that range sets the area and patrol [scan radii](/systems/target-selection/#scan-radius), so in the example the dog scans out to 10 cells on Guard Area instead of twice its bite's range. The Guard scan does not widen: a target found there must be in range of the weapon the object would fire at it.

In the second slot the weapon needs no `Projectile` or `Warhead`. In the first slot, give it a [`Projectile`](/keys/projectile/) and a [`Warhead`](/keys/warhead/#scope-weapontype) like any other first weapon; without them the game crashes, for example when a computer house rates the object as a threat to its base.
