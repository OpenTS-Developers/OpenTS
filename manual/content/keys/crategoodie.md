---
key: CrateGoodie
summary: Adds the vehicle to those that unit crates give at random.
section: crates#money-and-vehicles
when_omitted:
  kind: value
  value: "no"
---

Its [`TechLevel`](/keys/techlevel/#scope-aircrafttype), [`Prerequisite`](/keys/prerequisite/) and [`BuildLimit`](/keys/buildlimit/) don't matter. If the game option [`Bases`](/keys/bases/) is off, vehicles from [`BaseUnit`](/keys/baseunit/) don't appear.

Set it on at least one vehicle for each country. If there is none for the country of the player, a random unit crate gives neither a vehicle nor money.

It only works on vehicles, not on infantry or aircraft.
