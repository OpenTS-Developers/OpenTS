---
key: BuildLimit
summary: How many of this unit or building a player can have at the same time. A negative number limits how many they can build in the whole match.
section: production#build-limits
when_omitted:
  kind: value
  value: "2147483647"
---

With a positive limit, everything that the player owns counts, including captured units, those from crates and those from the start of the game. So do those in production and in the queue. Two other things count as well:

- For a vehicle with [`DeploysInto`](/keys/deploysinto/), the buildings that it deploys into. A limit for the MCV includes the Construction Yards.
- For infantry with [`VehicleThief=yes`](/keys/vehiclethief/), the vehicles that they have stolen, even when deployed, except aircraft.

With a negative limit, only what the player has built counts.

With a positive limit on a wall, an upgrade or something with [`Insignificant=yes`](/keys/insignificant/#scope-aircrafttype), players can still build any number of them. With [`DontScore=yes`](/keys/dontscore/), neither positive nor negative limits count the unit or building. If a vehicle with `DeploysInto` deploys into a building with `DontScore=yes`, that building isn't counted either.

The AI ignores the limit when it builds. But outside of missions, its AI triggers don't create a team with a unit that has reached its limit.
