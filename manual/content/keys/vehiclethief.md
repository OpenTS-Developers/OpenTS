---
key: VehicleThief
summary: Lets infantry steal enemy vehicles and landed aircraft.
section: capture#vehicle-thieves
when_omitted:
  kind: value
  value: "no"
---

If the thief has a [`BuildLimit`](/keys/buildlimit/) above `0`, the vehicles that a player has stolen count toward the limit of the thief as long as the player owns them. With `BuildLimit=1`, the player can't build another thief until the stolen vehicle is gone. Stolen aircraft don't count.

A thief that gets out of a destroyed vehicle or grounded aircraft has at most half of its `Strength` left. It doesn't get out if a passenger gets out, if the vehicle has [`DeathFrames`](/keys/deathframes/), or if it was deployed after it was stolen.
