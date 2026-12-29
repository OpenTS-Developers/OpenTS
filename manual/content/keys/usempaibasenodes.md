---
key: UseMPAIBaseNodes
summary: Lets the AI use base plans from the map in skirmish and multiplayer.
section: ai-base-building#base-plans-in-maps
see_also: [NodeCount, PercentBuilt, Allies]
when_omitted:
  kind: value
  value: "no"
---

The cell in the first line with a Construction Yard is ignored: the AI uses the place where its MCV deploys. All other cells are used as they are, so choose them for this starting position.

An AI whose section is missing, or has no [`NodeCount`](/keys/nodecount/) above `0`, makes its own plan. But it also follows the [rules for plans from a map](/systems/ai-base-building/#map-plan-rules), so it doesn't add power plants when it needs more power.

If a player leaves and the AI takes over, it uses the plan of this player's starting position.

To check that a plan is used, look in the [debug log](/using/debug-logging/) for a line such as `House Nod at waypoint 1 follows the [Spawn2] base plan (6 nodes)`.

Missions ignore this setting. They always use the plans in the sections of their houses.
