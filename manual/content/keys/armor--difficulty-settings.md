---
key: Armor
scope: difficulty-settings
label: Difficulty levels
summary: Divides the damage to units and buildings belonging to players and the AI at this difficulty level. Higher means less damage.
section: difficulty#multipliers
when_omitted:
  kind: value
  value: "1"
  note: "This is a [resetting key](/formats/ini-syntax/#resetting-keys). Repeat it in every rules file or map that has the section of the difficulty level, or it is reset to `1`."
---

Healing and damage that ignores armor, such as from C4, don't change.

[Other bonuses](/systems/warheads/#order-of-the-calculation), such as from armor crates and veterancy, reduce the damage further.
