---
key: AllowableUnits
summary: Infantry and vehicles that the player can choose for the dropships.
section: mission-settings#dropship-loadout
see_also: [AllowableUnitMaximums, StartingDropships, TechLevel]
when_omitted:
  kind: value
  value: ""
  note: "The player can choose from [all infantry and vehicles that meet some conditions](/systems/mission-settings/#dropship-loadout)."
---

```ini title="map file"
[Basic]
StartingDropships=2
AllowableUnits=E1,E2,SMECH
AllowableUnitMaximums=-1,-1,-1
```

Don't write spaces after the commas. A name that the game doesn't know is skipped, and all numbers in [`AllowableUnitMaximums`](/keys/allowableunitmaximums/) after it then belong to the wrong units.

Only enter infantry and land vehicles. Don't use aircraft or ships. A building can crash the game.
