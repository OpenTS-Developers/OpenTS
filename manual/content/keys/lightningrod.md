---
key: LightningRod
summary: Makes lightning strike the unit or building more often during ion storms.
section: ion-storms#lightning
see_also: [IonImmune, IonLightningRandomness]
when_omitted:
  kind: value
  value: "no"
---

When lightning doesn't strike a random cell, the game makes a list of possible targets and strikes one of them. Each vehicle, infantry unit and building on the map gets onto this list with a chance of 2%. `LightningRod=yes` raises the chance:

- to 42% for a building, as long as it is switched on
- to 12% for vehicles and infantry, unless the storm or an EMP has disabled them

It has no effect on aircraft.

A lightning rod doesn't protect a base. Other buildings can still be hit, and a strike on the lightning rod can also damage what is next to it.

Lightning is never aimed at units in a team with [`IonImmune=yes`](/keys/ionimmune/), except those with `LightningRod=yes`. They attract lightning but aren't damaged by it.
