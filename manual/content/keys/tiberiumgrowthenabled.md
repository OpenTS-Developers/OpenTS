---
key: TiberiumGrowthEnabled
summary: Lets Tiberium grow and spread on this map.
section: tiberium#growth-on-a-map
see_also: [TiberiumSpreads, TiberiumGrows]
when_omitted:
  kind: value
  value: "yes"
---

The trigger action [Tiberium growth...](/mapping/actions/taction-tib-growth/) turns growing and spreading on or off during a game.

If Tiberium should only start to grow later, don't set `TiberiumGrowthEnabled=no`. The Tiberium that is on the map at the start would normally not grow even after the action turns growth on. Use `yes`, and turn growth off with the same action in a trigger at the start. Loading a game that was saved while growth was off causes the same problem.
