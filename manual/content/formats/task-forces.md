---
format_id: taskforces
title: Task forces
summary: How to define which units a team consists of.
kind: record
route: /mapping/task-forces/
files:
  - AI.INI
  - AIFS.INI
  - map file
section: TaskForces
syntax: "<slot>=<count>,<ObjectType ID>"
registration: { section: TaskForces, id_from: value, entry_section: "<TaskForce ID>" }
fields:
  - { position: 1, label: Count, value: "How many, `1` or more", required: true }
  - { position: 2, label: Type, value: "ID of infantry, a vehicle or an aircraft", required: true }
key_scopes:
  - applies_to: TaskForce
source_files:
  - code/taskforc.cpp
  - code/emember.cpp
  - code/init.cpp
  - code/scenario.cpp
---

A TaskForce lists the units of a [team](/systems/ai-team-production/#teamtypes). Each line has one type of unit:

```ini title="ai.ini"
[TaskForces]
; after the original entries
500=TITANFORCE          ; example TaskForce

[TITANFORCE]
Name=Titans and Wolverines
0=3,MMCH                ; three Titans
1=2,SMECH               ; two Wolverines
```

| Part | In `0=3,MMCH` | What to enter |
| --- | --- | --- |
| Number of the line | `0` | `0` to `5`, so a TaskForce can have up to six types of units. Other lines are ignored |
| Count | `3` | How many of this unit |
| Type | `MMCH` | ID of infantry, a vehicle or an aircraft. The game skips lines with a building or an unknown ID |

:::danger
List each unit only once, and set a higher count instead. With two lines for the same unit, the team is never complete, and the game can crash when a trigger brings it as reinforcements.
:::

- An ID can have up to 23 characters. It can't be `none` or `<none>`.
- The label in front of the `=` in `[TaskForces]` has to be different for each entry in one file.

## Several files

The game first loads `ai.ini`, then `aifs.ini` with Firestorm, then the map. A later file can add TaskForces or change existing ones.

To change one, list its ID in `[TaskForces]` of the later file again and add its section. **Repeat all units**, even if you only want to change one, because the section replaces all units that an earlier file set for this TaskForce. Only `Name` and [`Group`](/keys/group/#scope-taskforce) can be left out.
