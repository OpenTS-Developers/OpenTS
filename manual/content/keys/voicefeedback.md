---
key: VoiceFeedback
summary: What a unit or building says when a hit takes its health below half.
section: eva-speech#hits-and-deaths
see_also: [VoiceDie, VoiceSelect, VoiceMove, VoiceAttack, DamageParticleSystems]
when_omitted:
  kind: value
  value: ""
---

The voice is only for the hit that takes the health below half, and the chance is 30%. If the same hit also takes the health below [`ConditionRed`](/keys/conditionred/), this voice isn't played. So a unit that loses much of its health with each hit rarely uses this voice.

If it is repaired to at least half of its health, it can say it again.
