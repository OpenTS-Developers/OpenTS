---
key: AllowableUnitMaximums
summary: Which units in AllowableUnits the player can choose for the dropships.
section: mission-settings#dropship-loadout
see_also: [AllowableUnits, StartingDropships]
when_omitted:
  kind: computed
  note: "About half of the units are set to `-1`. The others get unpredictable limits."
---

- `-1`: any number of this unit
- `0`: the unit isn't offered

Set one number for each unit in [`AllowableUnits`](/keys/allowableunits/), in the same order. Otherwise some units may be missing from the list of available units.

:::caution
Don't use numbers above `0`. They limit how many of this unit the player can choose, but then some of the chosen units can be missing when the dropships arrive.
:::
