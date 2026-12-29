---
key: BuildRefinery
summary: List of all refineries, so that the AI recognizes them.
section: ai-base-building#building-lists
when_omitted:
  kind: value
  value: ""
---

The hard AI plans two more of the first refinery in the list that has its country in [`Owner`](/keys/owner/), and the normal AI one more. This doesn't work if the refinery is the last building in its [base plan](/systems/ai-base-building/#base-plan), so make it a [`Prerequisite`](/keys/prerequisite/) of another building that the AI builds.

Enter all refineries, not only one for each country. The AI also uses the list to [replace harvesters](/keys/harvester/#scope-global-rules), and to notice that it has [no income](/systems/ai-base-building/#selling-and-rebuilding). With an empty list, it does neither. For the second, it also needs a harvester in [`HarvesterUnit`](/keys/harvesterunit/).

In skirmish and multiplayer, a unit [crate](/systems/crates/) normally gives a harvester to a player who has none. For this, the player needs a refinery from this list.
