---
key: Warhead
scope: particletype
label: Particles
summary: The warhead that gas, a flame or a web uses on everything in its cell.
section: [particle-systems#gas, firing-geometry#flames]
see_also: ["Damage", "MaxDC", "FinalDamageState", "BehavesLike"]
when_omitted:
  kind: value
  value: none
---

Without a warhead, gas and flames do no damage. Its [`Verses`](/keys/verses/) and [`Spread`](/keys/spread/#scope-warheadtype) determine how much damage each unit and building takes. Normally, it is less the farther they are from the middle of the particle.

[`AffectsAllies=no`](/keys/affectsallies/) has no effect here: gas and flames damage friendly units too. Only the unit that fires the flames is safe from them.

A particle with `BehavesLike=Web` needs a warhead with [`Webby=yes`](/keys/webby/) to catch infantry that enters its cell later.
