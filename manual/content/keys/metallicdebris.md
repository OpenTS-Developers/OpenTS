---
key: MetallicDebris
summary: Animations thrown as debris by destroyed units and buildings without DebrisTypes, by lightning strikes and by collapsing bridges.
section: debris#debris
see_also: [IonStormWarhead]
when_omitted:
  kind: value
  value: ""
---

Without [`Bouncer=yes`](/keys/bouncer/) in `art.ini`, an animation normally doesn't fly. It plays where the unit was destroyed.

:::danger
Don't empty this list, or the game crashes as soon as it needs an animation from it. If a unit or building should throw no debris, set its [`MaxDebris`](/keys/maxdebris/) to `0` instead.
:::
