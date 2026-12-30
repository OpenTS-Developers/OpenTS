---
format_id: teamtypes
title: Team types
summary: How to define teams for AI triggers and trigger actions.
kind: registry
route: /mapping/team-types/
files:
  - AI.INI
  - AIFS.INI
  - map file
registrations:
  - { section: TeamTypes, id_from: value, entry_section: "<TeamType ID>" }
key_scopes:
  - applies_to: TeamType
source_files:
  - code/teamtype.cpp
  - code/init.cpp
  - code/scenario.cpp
---

A TeamType connects a [TaskForce](/mapping/task-forces/), the units of the team, with a [script](/mapping/scripts/), what the team does. An [AI trigger](/mapping/ai-triggers/) or a trigger action then creates the [team](/systems/ai-team-production/#teamtypes):

```ini title="ai.ini"
[TeamTypes]
; after the original entries
500=TITANTEAM           ; example TeamType

[TITANTEAM]
Name=Titan attack
TaskForce=TITANFORCE    ; required, defined under [TaskForces]
Script=FACTORYSCRIPT    ; required, defined under [ScriptTypes]
Max=1                   ; required for AI triggers
```

- An ID can have up to 24 characters. It can't be `none` or `<none>`.
- The label in front of the `=` has to be different for each entry of the list in one file.
- Add new entries at the end of the list. The mission [Change team](/mapping/missions/tmission-teamchange/) uses the position of a TeamType in the list, counted from `0`, so inserting or removing an entry changes which team it creates.
- Map editors also write `TechLevel`, `Prebuild`, `Whiner` and `LooseRecruit`. They have no effect on a TeamType, so you can leave them out.

## Several files

The game first loads `ai.ini`, then `aifs.ini` with Firestorm, then the map. A later file can add TeamTypes or change existing ones.

To change one, list its ID in `[TeamTypes]` of the later file again and add a section with the settings that should be different. The others don't change. But always repeat [`House`](/keys/house/) if the TeamType has one, or its teams can go to another player.
