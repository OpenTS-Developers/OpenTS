---
key: StartFacing
summary: Direction of the turret when the construction animation of the building ends, in eighths of a turn.
section: deploying#turret-and-barrel
see_also: [StartPitch, IsJuggernaut, Artillary, LaserFence]
when_omitted:
  kind: value
  value: "0"
---

| Value | Direction |
| --- | --- |
| `0` | North, up and right on the screen |
| `2` | East, down and right |
| `4` | South, down and left |
| `6` | West, up and left |

The odd numbers are the directions in between.

It works for every building with a turret, including those from the sidebar. Buildings without a construction animation ignore it, such as those that are already on the map at the start.
