---
title: Keep the height bonus to sight range on high ground
category: fix
release: 0.3.0
targets:
- type: system
  id: map-visibility
  effect: changed
- type: key
  id: LeptonsPerSightIncrease
  effect: changed
credit:
- ZivDero
---

A vehicle, infantryman or structure high enough to earn a sight bonus of 130 percent or more got a wrong range instead: a smaller bonus, a range shorter than `Sight=`, or no sight at all. With the default `LeptonsPerSightIncrease=50` this began 650 leptons up, which an object on the seventh height level reaches, as does a jumpjet at the default [`CruiseHeight`](/keys/cruiseheight/) over the third. The bonus now keeps growing with height as [Sight range](/systems/map-visibility/#sight-range) describes, and every look still stops at ten cells.
