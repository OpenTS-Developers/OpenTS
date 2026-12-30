---
key: Groundspeed
scope: difficulty-settings
label: Difficulty levels
summary: Speed multiplier for the vehicles and infantry of players and AI with this difficulty level. Higher is faster.
section: difficulty#multipliers
when_omitted:
  kind: value
  value: "1"
  note: "This is a [resetting key](/formats/ini-syntax/#resetting-keys). Repeat it in every rules file or map that has the section of the difficulty level, or it is reset to `1`."
---

Jumpjets in flight and levitating units aren't affected, and vehicles underground keep the same speed. Aircraft use [`Airspeed`](/keys/airspeed/#scope-difficulty-settings).
