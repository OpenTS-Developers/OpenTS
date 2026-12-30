---
key: Airspeed
scope: difficulty-settings
label: Difficulty levels
summary: Speed multiplier for the aircraft of players and AI with this difficulty level. Higher is faster.
section: difficulty#multipliers
see_also: [Groundspeed, Speed]
when_omitted:
  kind: value
  value: "1"
  note: "This is a [resetting key](/formats/ini-syntax/#resetting-keys). Repeat it in every rules file or map that has the section of the difficulty level, or it is reset to `1`."
---

It only works on units with the `Fly` [locomotor](/systems/locomotors/#choosing-a-locomotor). Jumpjets have [their own settings](/systems/locomotors/#jumpjets) for flight, which don't depend on the difficulty.
