---
key: Allies
summary: Houses that this house treats as allies.
section: mission-settings#mission-houses
see_also: [Owner, AllyReveal, Edge]
when_omitted:
  kind: value
  value: ""
  note: "The house is only allied with itself."
---

In a mission, enter the names of countries. Don't write spaces after the commas, or the name after the space is ignored. Triggers can change alliances later, for example with [Make enemy...](/mapping/actions/taction-make-enemy/).

## Skirmish and multiplayer

On these maps, the starting positions can be allied from the beginning, for example for a cooperative map:

```ini title="map file"
[Spawn1]                ; whoever starts at waypoint 0
Allies=Spawn2,Nod
[Spawn2]                ; whoever starts at waypoint 1
Allies=Spawn1,Nod
```

`Spawn2` is a single player, and `Nod` means all players with this country. These alliances only work in one direction, so enter both. They are added to those from the [launch file](/formats/spawn-ini/#alliances).

Set [`Paranoid=no`](/keys/paranoid/) if human players should stay allied with the AI. Otherwise [the AI can end these alliances](/systems/base-attacked/#ai-alliances).
