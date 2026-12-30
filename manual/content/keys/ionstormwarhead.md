---
key: IonStormWarhead
summary: Warhead of the lightning in ion storms.
section: ion-storms#lightning
see_also: [IonLightningDamage, IonImmune]
when_omitted:
  kind: value
  value: none
---

:::danger
The warhead needs at least one animation in its [`AnimList`](/keys/animlist/), or the game crashes when lightning strikes.
:::

Give the lightning a warhead that no weapon uses. Units in a team with [`IonImmune=yes`](/keys/ionimmune/) are immune to all explosions with this warhead, even if they come from a weapon.

With [`Bright=yes`](/keys/bright/#scope-warheadtype) on the warhead, there is a flash of light at each strike.
