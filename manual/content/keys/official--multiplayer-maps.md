---
key: Official
scope: multiplayer-maps
label: Map download
summary: Keeps players who don't have the map from downloading it from the host of a LAN game.
section: starting-forces#lan-games
see_also: ["Name"]
when_omitted:
  kind: value
  value: "no"
---

With `yes`, a player whose map is missing or a different version gets a message that the map wasn't found, and leaves the game. Only the setting in the host's map matters.

Enter `Official=no` if you want the download. Without the line, the map can use the setting of another `.MPR` file.

Maps in a [map pack](/systems/starting-forces/#map-packs) are never downloaded, even with `no`.
