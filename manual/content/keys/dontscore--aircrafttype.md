---
key: DontScore
scope: aircrafttype
label: Units and buildings
summary: Keeps this unit or building out of kill counts, points, experience and most house totals.
section: leaving-a-match#score-screen
see_also: ["Insignificant"]
when_omitted:
  kind: value
  value: "no"
---

When a unit or building with `DontScore=yes` is destroyed, it still counts as a loss for its owner (unless it is a building that also has [`Insignificant=yes`](/keys/insignificant/#scope-aircrafttype)), and destruction triggers still fire. Capturing it still gives its cost in points to the new owner, but no kill count.

`DontScore=yes` also leaves it out of most house totals:

- It doesn't keep its owner in the match, and isn't counted by trigger events that check what a house has, such as [Destroyed, All...](/mapping/events/tevent-all-destroyed/) and [Building exists...](/mapping/events/tevent-building-exists/).
- It isn't counted by [AI trigger conditions](/mapping/ai-triggers/#conditions) or by either positive or negative [`BuildLimit`](/keys/buildlimit/) values.
- A building with `DontScore=yes` doesn't satisfy [`Prerequisite`](/keys/prerequisite/) or [`AuxBuilding`](/keys/auxbuilding/).
- If a player only has buildings with `DontScore=yes`, they can't use Sell Mode, Repair Mode or Power Mode.

Don't set it on refineries, landing pads, service depots or Construction Yards. Harvesters and aircraft don't find them automatically then, and neither do vehicles on the `Repair` mission.
