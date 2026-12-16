---
key: TargetZoneScan
summary: Whether an object's whole-map target scan accepts targets outside the area it can move through.
see_also: ["system:target-selection", "MovementZone"]
when_omitted:
  kind: value
  value: "Same"
---

```ini title="rules.ini"
[MYBOAT]        ; a UnitType registered in [VehicleTypes]
MovementZone=Water
TargetZoneScan=InRange
```

A vehicle or infantryman that scans the whole map for a target normally skips a target standing in a different [movement zone](/glossary/#movement-zone), an area it cannot reach by moving. `TargetZoneScan` changes that test. With the example above, a boat accepts a structure on the shore when its weapon reaches the structure from the water.

| Value | A target in another movement zone is accepted |
| --- | --- |
| `Same` | Never |
| `InRange` | When a cell of the object's own movement zone near the target is within range of the weapon the object would fire at it. The search for that cell works outward from the target in rings and takes the cell nearest the target on the first ring that has one |
| `Any` | Always |

Values are matched without regard to case. An unrecognized value leaves the setting unchanged.

The key changes only the test that a whole-map scan applies to each candidate. A scan of the cells around the object still skips cells in other movement zones. Structures and aircraft never test movement zones, so the key has no effect on them, and neither does a scan limited to weapon range. [Why a candidate is rejected](/systems/target-selection/#why-a-candidate-is-rejected) lists the other tests.

A team script action that sends the team to a building of a given type, such as [Attack enemy building](/mapping/missions/tmission-attack-building-with-property/), skips a building that no member of the team accepts. Only members in formation count, and so does every aircraft member; a team with none skips nothing. Unlike the scan above, this test covers every member, and each applies its own type's value: `Same` accepts a building in the member's movement zone, `InRange` also accepts one the member's weapon reaches from that zone, tested as above, and `Any` accepts every building. A member that burrows, an aircraft and a jumpjet infantryman accept every building whatever the value, and so does a member in the border strip just outside the playable area, where reinforcements enter the map.

With `InRange`, the range test measures from the cell found to the target's cell in whole cells, rounded down, so it can differ from the weapon's real reach by up to a cell. An object that accepts such a target still has to move to a cell from which it can fire.
