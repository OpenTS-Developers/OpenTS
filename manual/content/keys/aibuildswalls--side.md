---
key: AIBuildsWalls
scope: side
label: Sides
summary: Lets the AI build walls around its base when it plays this side.
section: ai-base-building#walls
see_also: [AIBaseDefensesWithWalls]
when_omitted:
  kind: computed
  note: "The second side uses [`NodAIBuildsWalls`](/keys/nodaibuildswalls/). If that is missing, and for all other sides, it is `yes`."
---

The default is also `yes` for a new side. Set `no` if its countries have no walls or no gates, or the game can crash.

Without walls, the AI always builds the defenses of [`AIBaseDefensePlaceholders`](/keys/aibasedefenseplaceholders/). With walls, it only does so with [`AIBaseDefensesWithWalls=yes`](/keys/aibasedefenseswithwalls/).

If a later file, such as a map, sets [`NodAIBuildsWalls`](/keys/nodaibuildswalls/), it replaces the value of the second side.
