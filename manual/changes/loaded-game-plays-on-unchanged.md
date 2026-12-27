---
title: Continue a loaded game as the uninterrupted game would have played on
category: fix
release: 0.3.0
targets:
- type: format
  id: save-games
  effect: changed
credit:
- EJ
---

A loaded game played out differently from the same game without the save and the load, even with the same commands. A save now keeps the state behind those differences:

- The random number sequence and the numbers given to new objects continue where the save left them.
- Tiberium grows and spreads in the order it had been queued in. Loading used to queue the cells again.
- Vehicles and infantry choose the same path between equally short ones.
- A computer player sends its damaged vehicles to the service depots that stood when the game was saved.
- An ion blast still spreading goes on after the load, and an EMP blast still in effect ends on time.
- A unit saved while it crosses the edge of the playable area carries on as before. A unit on its way out used to stay on the map for good, and a unit on its way in counted as arrived too early.
- Vehicles and aircraft that an ion storm has shut down keep the motion they had.
- A projectile that splits, such as a cluster missile, picks its targets in the same order.
- A flame weapon's stream wavers from side to side at once. After a load it was straight until the first sonic wave.
