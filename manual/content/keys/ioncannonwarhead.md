---
key: IonCannonWarhead
summary: Warhead of ion cannon strikes, which determines how much damage each armor type takes.
section: superweapons#ion-cannon
see_also: [IonCannonDamage]
when_omitted:
  kind: value
  value: none
---

Without a warhead, the strike does no damage.

If the warhead has [`Wall=yes`](/keys/wall/#scope-warheadtype) and bridges can be destroyed, the strike damages a bridge regardless of its [`BridgeStrength`](/keys/bridgestrength/). Every weapon with the same warhead can do this too.
