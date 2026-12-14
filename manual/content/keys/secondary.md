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

An object fires its second weapon at a target only the second weapon may hit, judged by each projectile's [`AA`](/keys/aa/), [`AG`](/keys/ag/), [`AN`](/keys/an/) and [`AS`](/keys/as/). When both weapons may hit the target, it fires the second weapon only where it scores higher than the first. Each weapon scores by its warhead's [`Verses`](/keys/verses/) value against the target's armor. The score doubles while the target is in that weapon's range and drops to zero while the weapon cannot fire at it. A tie goes to the first slot. An aircraft never fires this slot. [Which weapon the score assumes](/systems/target-selection/#which-weapon-the-score-assumes) gives the full rule, including how a web weapon overrides the scores.

A [`NeverUse=yes`](/keys/neveruse/) weapon in this slot can extend the [scan radius](/systems/target-selection/#scan-radius) even though the object never fires it.

An elite object keeps this weapon: only the first slot switches to [`Elite`](/keys/elite/). A structure fitted with an upgrade that has a second weapon of its own uses the upgrade's weapon in this slot instead.

A laser or sonic weapon in this slot takes some of its settings from the weapon in the first slot, as [`IsLaser`](/keys/islaser/) and [`IsSonic`](/keys/issonic/) describe.

Writing `none` or `<none>` empties the slot. An ID with no section of its own registers a WeaponType with only its defaults.
