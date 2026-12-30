---
key: PropulsionSoundEffect
summary: Sounds of levitating units when they accelerate. One of them is played at random.
section: locomotors#thrust
see_also: ["AccelerationProbability", "AccelerationDuration"]
when_omitted:
  kind: value
  value: ""
---

The thrusts of all levitating units on the map are counted together. The sound plays at full volume, even if the unit is far away or in the shroud.

Don't put spaces after the commas, or the sounds that follow those spaces are ignored. To remove a list from an earlier file, enter `<none>`, because an empty value has no effect.
