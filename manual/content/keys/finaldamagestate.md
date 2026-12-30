---
key: FinalDamageState
summary: Last frame of its animation at which a flame does damage.
section: particle-systems#flames
see_also: ["EndStateAI", "MaxDC", "Damage", "Normalized"]
when_omitted:
  kind: inherited
  note: The value of `EndStateAI` in the same section.
---

This is a [resetting key](/formats/ini-syntax/#resetting-keys). Repeat it in every rules file or map that has the section of the particle, or it is reset to the value of [`EndStateAI`](/keys/endstateai/).
