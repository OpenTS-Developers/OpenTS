---
key: Weight
summary: "How heavy a vehicle is: whether it damages ice, how much explosions rock it, and whether a ship sinks when it is destroyed."
section: [terrain#ice, warheads#rocking]
when_omitted:
  kind: value
  value: "1"
---

Vehicles with [`Naval=yes`](/keys/naval/) that weigh at least the [`ShipSinkingWeight`](/keys/shipsinkingweight/) sink when they are destroyed. Lighter ones and submarines explode. [`Sinks`](/keys/sinks/) changes this.
