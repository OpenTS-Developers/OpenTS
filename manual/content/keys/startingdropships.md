---
key: StartingDropships
summary: Number of dropships that the player fills with units before a mission.
section: mission-settings#dropship-loadout
see_also: [AllowableUnits, AllowableUnitMaximums]
when_omitted:
  kind: value
  value: "0"
---

:::danger
Don't set it above `3`, or the game can crash.
:::

If the screen doesn't appear, look for `loadout art is missing` in the [debug log](/using/debug-logging/). The screen needs `LOADOUT.SHP`, `PILOTLIT.SHP`, `XXICON.SHP`, `DGREEN1.SHP` to `DGREEN4.SHP`, `DROPSHIP.PAL`, `CAMEO.PAL`, and a background for this number of dropships: `DROP0001.SHP`, `DROP0002.SHP` or `DROP0003.SHP`.
