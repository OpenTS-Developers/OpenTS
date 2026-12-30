---
key: PlayerControl
summary: Lets the player command this house in a mission.
section: mission-settings#mission-houses
when_omitted:
  kind: value
  value: "no"
---

Several houses can have it. The player can then give orders to the units and buildings of all of them, but only build with the house from [`Player`](/keys/player/). The AI doesn't build or attack with the others either, so give them everything that they need.

The house also gets the [difficulty level](/systems/difficulty/) of the player.

Use the house from `Player` in the actions [Winner is...](/mapping/actions/taction-win/) and [Loser is...](/mapping/actions/taction-lose/). With another one, "Winner is" makes the player lose, even if the player commands it.
