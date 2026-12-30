---
key: AARate
summary: Time until armed buildings on this mission look for targets again, in minutes at 15 fps.
section: target-selection#reaction-time
see_also: [Rate, SAM, HasStupidGuardMode]
when_omitted:
  kind: inherited
  note: "The `Rate` of the same mission."
---

Despite the name, it applies to all targets, not only to aircraft. It only has an effect in `[Guard]`, `[Area Guard]` and `[Sticky]`.

`0` uses the `Rate` of the mission. For the fastest reaction, set a very small value such as `.001`.

This is a [resetting key](/formats/ini-syntax/#resetting-keys). Repeat it in every rules file or map that has the section of the mission, or it is reset to `Rate`.
