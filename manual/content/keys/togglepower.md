---
key: TogglePower
summary: Whether the player can switch the building off and on.
section: [power#switching-buildings-off, power#buildings-that-need-power]
when_omitted:
  kind: value
  value: "yes"
---

With `TogglePower=no`, a building with [`Powered=yes`](/keys/powered/) that uses power still can't fire during low power. But its animations still play, so it looks as if it's working.

Triggers and the map file can switch off a building with `TogglePower=no`. The player then can't switch it on again.

A deployed vehicle ([`UndeploysInto`](/keys/undeploysinto/)) can't be switched off even with `TogglePower=yes`, unless it is a Construction Yard. On an [upgrade](/keys/powersupbuilding/), the setting has no effect.
