---
key: TaskForce
summary: The units that the team consists of, and how many of each.
section: ai-team-production#teamtypes
see_also: [Script, House, Group, Max]
when_omitted:
  kind: value
  value: none
---

:::danger
Set a TaskForce for every TeamType. Without one, the game crashes when the team is created, or while the map loads if an AI trigger uses the TeamType.
:::

If the ID of the TaskForce is misspelled, the team never gets any units.
