---
key: SinkingSound
scope: global-rules
label: Rules-wide sinking sound
when_omitted:
  kind: value
  value: none
---

```ini title="rules.ini"
[AudioVisual]
SinkingSound=MYSINK ; a sound ID registered in SOUND.INI
```

A vehicle plays this sound at its position once, as it starts to sink, when its type sets no [`SinkingSound`](/keys/sinkingsound/#scope-unittype) of its own. It plays for vehicles of every house. A vehicle sinks when it is destroyed on water and its type [sinks](/keys/sinks/), or when ice breaks under it and it cannot swim, as [`IceBreakingWeight`](/keys/icebreakingweight/) describes.

A name that matches no [registered sound](/formats/sound-ini/) is ignored; with no sound already set, nothing plays.
