---
key: ShipSinkingWeight
summary: Weight at or above which a naval vehicle destroyed on water sinks.
see_also: ["Sinks", "Weight", "Naval"]
when_omitted:
  kind: value
  value: "3"
---

```ini title="rules.ini"
[General]
ShipSinkingWeight=3
```

A [`Naval=yes`](/keys/naval/#scope-unittype) vehicle whose [`Weight`](/keys/weight/) is at or above this value sinks when it is destroyed on water, instead of exploding. A lighter naval vehicle, and any vehicle that is not naval, explodes.

A type that sets [`Sinks`](/keys/sinks/) ignores this value: `Sinks=yes` makes it sink and `Sinks=no` makes it explode, whatever its weight. `Sinks` also lists the other conditions for sinking, such as standing on water and not on a bridge.
