---
key: House
summary: Owner of the teams that trigger actions create, as a country or a spawn house.
section: ai-team-production#teamtypes
see_also: [TaskForce, Script, Waypoint]
when_omitted:
  kind: value
  value: none
---

On multiplayer maps, use a [spawn house](/formats/scenario-objects/#spawn-houses) such as `Spawn1` or `<Player @ A>`. The team then belongs to the player at this starting position. With a country, it belongs to the first player who has this country.

If nobody has the country or the starting position, no team is created.

If a map changes a TeamType from `ai.ini`, repeat `House` there. Otherwise, a team of a spawn house can go to another player with the same country.
