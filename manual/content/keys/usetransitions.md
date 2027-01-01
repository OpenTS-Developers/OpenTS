---
key: UseTransitions
summary: Changes the light on a random map during the match. Needs Firestorm.
section: map-generation#time-of-day
see_also: [Time, UseIonStorms, Biome]
when_omitted:
  kind: value
  value: "no"
  note: The light doesn't change.
---

To change how the light behaves, make your own version of the file for the time of day. The game only uses its triggers, tags and `[VariableNames]`. The triggers can change the brightness with [Set ambient light...](/mapping/actions/taction-set-ambient-light/).

:::danger
Each of these files needs a tag with the name `Light On/Off`, or the game can crash. The floodlights get this tag, so its trigger can switch them.
:::

```ini title="day.ini"
[Tags]
01000002=2,Light On/Off,01000001 ; tag for the floodlights, then its trigger
```

Keep IDs unique across this file, `ion.ini` and any map file with [`RandomMap=yes`](/keys/randommap/). In such a map file, the game also replaces the local variables with the ones from the file for the time of day, even if that file has none.
