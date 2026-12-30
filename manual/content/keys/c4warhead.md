---
key: C4Warhead
summary: Warhead of demolition charges and of other damage that doesn't come from a weapon, such as crashing aircraft and Tiberium explosions.
section: capture#demolition-charges
when_omitted:
  kind: value
  value: none
---

Set a warhead with an [`AnimList`](/keys/animlist/), or there is no explosion to see when, for example, an aircraft is shot down or a Tiberium tree is destroyed.

The [`Verses`](/keys/verses/) of the warhead matter for:

- Tiberium that explodes, and harvesters that explode with their load
- crashing aircraft
- overlays with [`Explodes=yes`](/keys/explodes/#scope-overlaytype), such as barrels
- the damage to buildings during [low power](/systems/power/#damage)

They don't matter for:

- demolition charges, and engineers with the game option [Multi Engineer](/systems/capture/#multi-engineer)
- Tiberium poisoning
- laser fences and firestorm walls
- units on a bridge that collapses

Infantry that is killed by one of these, except a laser fence, dies with the warhead's [`InfDeath`](/keys/infdeath/).

With [`AffectsAllies=no`](/keys/affectsallies/), charges do no damage to buildings of the infantry's owner and allies as long as the infantry lives.
