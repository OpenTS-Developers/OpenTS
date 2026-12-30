---
key: ExitCoord
summary: Moves the point where infantry appears when it leaves a barracks, for example to fit the door.
section: production#infantry
see_also: [GDIBarracks, NODBarracks, WeaponsFactory]
when_omitted:
  kind: value
  value: 0,0,0
---

It only works for the exits of [`GDIBarracks`](/keys/gdibarracks/) and [`NODBarracks`](/keys/nodbarracks/). If the exit is blocked, infantry leaves through another cell, and the value isn't used.

The point is in the cell of the building next to the exit. These values work everywhere:

| `ExitCoord` | Position in the cell, as seen on the screen |
| --- | --- |
| `0,0,0` | Middle |
| `-64,64,0` | Left |
| `64,-64,0` | Right |
| `64,64,0` | Bottom |

Avoid other values. They only work if the barracks stands above height level 0 of the map. At level 0, infantry appears at one of these four points instead.
