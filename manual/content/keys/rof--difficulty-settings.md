---
key: ROF
scope: difficulty-settings
label: Difficulty levels
summary: Multiplies the time between shots for players and the AI at this difficulty level. Higher means slower fire.
section: difficulty#multipliers
when_omitted:
  kind: value
  value: "1"
  note: "This is a [resetting key](/formats/ini-syntax/#resetting-keys). Repeat it in every rules file or map that has the section of the difficulty level, or it is reset to `1`."
---

The delays between the shots of a [burst](/systems/weapons/#bursts) don't change, and neither do the delays of buildings that still have more than one round of [`Ammo`](/keys/ammo/). Sonic weapons, railguns, and weapons with fire or spark particles normally aren't affected.
