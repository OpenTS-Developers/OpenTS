---
key: AffectsAllies
summary: Controls whether this warhead damages or heals objects allied to its source's house.
see_also: [Verses, Webby, "system:warheads"]
when_omitted:
  kind: value
  value: "yes"
---

`AffectsAllies=no` keeps structures, vehicles, infantry and aircraft from losing or gaining strength if they belong to the source's house or a house it considers an ally. This covers forced damage and healing. The setting applies only when the hit has a credited source.

```ini title="rules.ini"
[SomeWarhead]
AffectsAllies=no
```

[Warheads and damage](/systems/warheads/#damage-from-an-allied-source) explains how one-way alliances and effects such as webbing interact with this setting.
