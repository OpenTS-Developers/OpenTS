---
key: BridgeExplosions
summary: Explosions that appear when a high bridge collapses.
section: terrain#bridges
see_also: [MetallicDebris, BridgeStrength, C4Warhead]
when_omitted:
  kind: value
  value: ""
---

Nearly every cell that falls shows a random one of these animations. Low bridges don't use them.

Half of the explosions also throw a piece of [`MetallicDebris`](/keys/metallicdebris/). Don't empty that list while `BridgeExplosions` is set, or the game can crash when a bridge collapses. Without `BridgeExplosions`, there is no debris either.
