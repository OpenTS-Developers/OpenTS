---
key: DecloakToFire
summary: Whether the weapon's owner must be fully visible to fire it.
see_also: [Cloakable, Underwater, "system:cloaking"]
when_omitted:
  kind: value
  value: "yes"
---

```ini title="rules.ini"
[MyTorpedo]          ; example WeaponType for a submarine
DecloakToFire=no
```

An object that is hidden or part way through either fade cannot fire a `DecloakToFire=yes` weapon. When it tries to, it starts to uncloak and does not fire. An aircraft may fire such a weapon during either fade, and is refused only while fully hidden. [Losing a cloak](/systems/cloaking/#losing-a-cloak) lists this with the other events that end a cloak.

The cloak test is made for the weapon the object chose. A weapon fired along with it is not tested on its own, and some objects handle a refusal differently:

- A structure whose upgrade fires both weapons in one volley tests the weapon it would choose for the target, then fires both.
- A [`SAM=yes`](/keys/sam/) structure tests its first weapon and fires its second along with it. When the test refuses the first weapon, the structure neither fires nor uncloaks; it waits until the test passes or it drops the target.
- An aircraft on a strafing run is tested before the first shot only. The later shots of the run fire whatever its cloak state.

A `DecloakToFire=no` weapon fires whatever the cloak state of its owner, and firing it does not end the cloak or restart the [`CloakDelay`](/keys/cloakdelay/) countdown. The owner's other ways of losing the cloak still apply, so a hidden submarine that is hit still uncloaks.

This setting does not change when an object can start to cloak. A visible object stays visible while reloading or while its target is in range of the [weapon it would fire](/systems/target-selection/#weapon-range).

A human player's object that can cloak by itself does not scan for targets while on the Guard mission, whatever this key says; see [when an object scans](/systems/target-selection/#mission-entry-points).
