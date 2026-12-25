---
key: VoiceSinking
summary: The voice a vehicle plays as it starts to sink.
see_also: [SinkingSound, VoiceDie, Sinks]
when_omitted:
  kind: value
  value: none
---

```ini title="rules.ini"
[MYBOAT]   ; a UnitType registered in [VehicleTypes]
VoiceSinking=MYBOAT_ABANDON ; a sound ID registered in SOUND.INI
```

A vehicle of this type plays this sound at its position once, as it starts to sink, together with its [`SinkingSound`](/keys/sinkingsound/). It plays for vehicles of every house. The key takes one sound ID.

A vehicle sinks when it is destroyed on water and its type [sinks](/keys/sinks/), or when ice breaks under it and it cannot swim, as [`IceBreakingWeight`](/keys/icebreakingweight/) describes. A vehicle destroyed on water also plays its [`VoiceDie`](/keys/voicedie/) as it is destroyed, before it starts to sink.

A name that matches no [registered sound](/formats/sound-ini/) is ignored.
