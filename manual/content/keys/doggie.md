---
key: Doggie
summary: "Makes infantry behave like the Tiberian Fiend: it doesn't lie down when it is hit, and it rests on Tiberium."
section: capture#tiberian-fiends
see_also: [Fraidycat, Fearless, ConditionRed, DeadBodies, InfDeath, "system:tiberium"]
when_omitted:
  kind: value
  value: "no"
---

It doesn't change what the infantry attacks. That depends on its [weapon](/systems/weapons/) and [warhead](/systems/warheads/). To let it attack disguised infantry automatically, set [`DetectDisguise=yes`](/keys/detectdisguise/).

The infantry needs a `Die5` animation in its [`Sequence`](/keys/sequence/). It is played when a warhead with [`InfDeath=4`](/keys/infdeath/) or `5` kills the infantry. Without `Die5`, it can survive the hit.

With [`Fearless=yes`](/keys/fearless/), it doesn't run to Tiberium when it is hit.
