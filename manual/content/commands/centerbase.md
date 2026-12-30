---
command_id: CenterBase
---

Moves the view to the player's Construction Yard, which is a building listed in [`BuildConst`](/keys/buildconst/). If there are several, it is the [primary](/systems/production/#primary-factory) one, or the last one built if none of them is primary.

Without a Construction Yard, the view moves to another building of the player. Without any, or if there are only deployed vehicles, it moves to an MCV, which is a vehicle listed in [`BaseUnit`](/keys/baseunit/).

This also ends [Follow](/commands/follow/).
