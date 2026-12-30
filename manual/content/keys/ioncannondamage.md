---
key: IonCannonDamage
summary: Damage of an ion cannon strike before the armor of the target is considered.
section: superweapons#ion-cannon
see_also: [IonCannonWarhead]
when_omitted:
  kind: value
  value: "700"
---

A single target can't take more than [`MaxDamage`](/keys/maxdamage/).

A higher value also changes what the AI fires at. [`AIIonCannonPowerValue`](/keys/aiioncannonpowervalue/) and the similar settings for other targets only apply to units and buildings whose health isn't higher than `IonCannonDamage`.
