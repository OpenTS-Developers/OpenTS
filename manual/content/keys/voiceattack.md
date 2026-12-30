---
key: VoiceAttack
summary: What a unit or building says when the player orders it to attack.
section: eva-speech#unit-voices
see_also: [VoiceMove, VoiceSelect, VoiceDie, VoiceFeedback]
when_omitted:
  kind: value
  value: ""
---

Units with a [healing weapon](/systems/repair/#healing-weapons) also use it when they are ordered to heal or repair something. Orders to capture a building or plant C4 use [`VoiceMove`](/keys/voicemove/).

Without `VoiceAttack`, the unit is silent. It doesn't use its `VoiceMove` instead.
