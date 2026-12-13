---
key: SinkingSound
scope: unittype
label: Vehicle sinking sound
see_also: [VoiceSinking, Sinks]
when_omitted:
  kind: inherited
  note: The vehicle plays the rules-wide SinkingSound instead.
---

```ini title="rules.ini"
[MYBOAT]   ; a UnitType registered in [VehicleTypes]
SinkingSound=MYBOAT_SINK ; a sound ID registered in SOUND.INI
```

A vehicle of this type plays this sound at its position once, as it starts to sink, in place of the [rules-wide `SinkingSound`](/keys/sinkingsound/#scope-global-rules). A vehicle sinks when it is destroyed on water and its type [sinks](/keys/sinks/), or when ice breaks under it and it cannot swim, as [`IceBreakingWeight`](/keys/icebreakingweight/) describes.

A name that matches no [registered sound](/formats/sound-ini/) is ignored.
