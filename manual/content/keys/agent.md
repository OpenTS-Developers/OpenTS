---
key: Agent
summary: Makes infantry a spy, which shows its player what an enemy building is producing, for example.
section: capture#spies
when_omitted:
  kind: value
  value: "no"
---

Unlike [`Engineer`](/keys/engineer/#scope-infantrytype) and [`C4`](/keys/c4/), `Agent` doesn't turn on [`Infiltrate`](/keys/infiltrate/). Without `Infiltrate=yes`, players can't send the spy into a building.

Infantry that also has `Engineer=yes` is only an engineer and never spies.

If a spy enters a deployed vehicle, other than a Construction Yard, it takes the vehicle over instead of spying on it.
