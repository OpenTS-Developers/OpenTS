---
key: Hospital
summary: Admits one damaged infantry at a time and heals it to full strength.
see_also: ["system:repair"]
when_omitted:
  kind: value
  value: "no"
---

A hospital heals damaged infantry free of charge, one at a time. With the player's infantry selected, pointing at an allied hospital shows the enter cursor when the infantry is below full strength and **all of** the following hold:

- it is not under construction, being sold, or still playing its buildup;
- it is switched on;
- its [`Ammo`](/keys/ammo/) count is not zero.

Otherwise the cursor shows that the infantry cannot enter.

A hospital that is already treating an infantryman offers the cursor too. The infantryman sent there walks over and waits beside it, and enters when the hospital finishes with the current patient. [Hospitals and armories](/systems/repair/#hospitals-and-armories) covers the wait, the refusal of an infantryman already sent there when the hospital is switched off, and what happens when the visits run out.

Each admission uses one point of `Ammo` while any remain. Most structures refill an empty `Ammo` count at once. A hospital never does, and neither does an [`Armory=yes`](/keys/armory/) structure, so every point is one patient. A count below zero never runs out, so a hospital whose type sets no `Ammo` treats patients without limit.

The patient gains [`IRepairStep`](/keys/irepairstep/) strength each time the [`IRepairRate`](/keys/irepairrate/) interval passes, and leaves once it reaches full strength. A patient that is already at full strength when the first interval passes leaves at once, and the admission still spends a point when the count is limited.

A hospital can hold a [rally point](/systems/production/#rally-points). A released patient walks to the exit cell first and heads for the rally point the next time it is idle.
