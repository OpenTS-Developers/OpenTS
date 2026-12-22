---
key: Secondary
summary: The WeaponType in the object type's second weapon slot.
see_also: ["system:target-selection"]
when_omitted:
  kind: value
  value: none
---

```ini title="rules.ini"
[MYTANK] ; example UnitType
Primary=MyCannon      ; each names its own weapon section
Secondary=MyMachineGun
```

An aircraft never fires its second weapon. A vehicle, soldier or structure choosing between weapons picks the second when it alone may hit the target's [kind](/systems/target-selection/#target-kinds). When both may hit, each scores by its warhead's [damage multiplier](/systems/target-selection/#the-threat-score) against the target, doubled if the target is in range of that weapon. The first weapon wins a tie. [Weapon choice](/systems/target-selection/#which-weapon-the-score-assumes) explains how firing restrictions affect the scores and how web weapons override them.

A structure can keep a target beyond its first weapon's reach when it chooses the second weapon and the target is [in range](/systems/target-selection/#weapon-range) of that weapon.

A [`NeverUse=yes`](/keys/neveruse/) weapon in this slot can extend the [scan radius](/systems/target-selection/#scan-radius) even though the object never fires it.

An elite object keeps this weapon: only the first slot switches to [`Elite`](/keys/elite/). A structure fitted with an upgrade that has a second weapon of its own uses the upgrade's weapon in this slot instead.

A laser or sonic weapon in this slot takes some of its settings from the weapon in the first slot, as [`IsLaser`](/keys/islaser/) and [`IsSonic`](/keys/issonic/) describe.

Writing `none` or `<none>` empties the slot. An ID with no section of its own registers a WeaponType with only its defaults.
