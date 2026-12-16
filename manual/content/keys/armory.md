---
key: Armory
summary: Admits one infantry at a time and promotes it when the servicing delay elapses.
see_also: ["system:veterancy"]
when_omitted:
  kind: value
  value: "no"
---

An `Armory=yes` building promotes infantry that the player sends into it. It takes one infantry at a time, holds it for the servicing delay that [`IRepairRate`](/keys/irepairrate/) sets, then promotes and releases it.

The player gets the enter cursor for their own infantry that is not yet elite when **all of** these hold:

- the building is theirs or an ally's;
- it is not under construction, being sold, or still playing its buildup;
- it is switched on;
- its [`Ammo`](/keys/ammo/) count is not zero.

The building also offers the cursor while it is servicing another infantryman: the infantryman sent there walks over and waits beside it, and enters when the building is free. [Hospitals and armories](/systems/repair/#hospitals-and-armories) covers the wait, the refusal of an infantryman already sent there when the building is switched off, and what happens when the visits run out.

The promotion depends on the infantry's rank when it enters. Infantry below rookie leaves as a veteran, and any other infantry leaves as elite, so a rookie skips the veteran rank. [`VeteranCap`](/keys/veterancap/) limits the result: with the default limit of `1`, every admission leaves the infantry veteran. [Promotion without kills](/systems/veterancy/#promotion-without-kills) compares the armory with the other sources of rank.

An armory can hold a [rally point](/systems/production/#rally-points). A released infantryman walks to the exit cell first and heads for the rally point the next time it is idle.

[Hospitals and armories](/systems/repair/#hospitals-and-armories) covers the full admission order and the servicing delay. At the default settings, the same `IRepairRate` keeps infantry in an armory about fourteen times longer than in a hospital.

:::caution[Set `Ammo` to limit the promotions]
Each admission uses one point of `Ammo` while any remain. Like a hospital, and unlike other buildings, an armory never restocks. A type that sets no `Ammo` promotes without limit, so set `Ammo` to the number of promotions the building should give.
:::
