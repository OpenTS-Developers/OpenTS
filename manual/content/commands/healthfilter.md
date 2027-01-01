---
command_id: HealthFilter
---

The first press keeps only the units and buildings with the worst health in the selection. Each further press selects the next level instead:

1. Red: health at or below [`ConditionRed`](/keys/conditionred/)
2. Yellow: health above [`ConditionRed`](/keys/conditionred/) and at or below [`ConditionYellow`](/keys/conditionyellow/)
3. Green: all others

After green, it starts again with red. Levels without units are skipped.

For example, a player has selected ten tanks, two at red and three at yellow health. The first press selects the two, the second one the three, the third one the other five, and the fourth one the two again.

To use the hotkey on another group, the player selects it first. If all units of the new group are at the same level, the hotkey has no effect.

[Health Filter (Add Lower)](/commands/healthfilteraddlower/) adds the next level to the selection instead. To narrow the selection by rank too, use [Veterancy Filter](/commands/veterancyfilter/) before or after this hotkey.
