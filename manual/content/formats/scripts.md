---
format_id: scripts
title: Scripts
summary: How to define what a team does, as a list of missions.
kind: record
route: /mapping/scripts/
files:
  - AI.INI
  - AIFS.INI
  - map file
section: ScriptTypes
syntax: "<slot>=<mission>,<argument>"
registration: { section: ScriptTypes, id_from: value, entry_section: "<Script ID>" }
fields:
  - { position: 1, label: Mission, value: "Number of the [mission](/mapping/missions/), `0` to `52`", required: true }
  - { position: 2, label: Argument, value: "Number that the mission needs, or `0` if it needs none", required: true }
key_scopes:
  - applies_to: ScriptType
related:
  - { type: mission, id: TMISSION_ATTACK }
source_files:
  - code/script.cpp
  - code/tmission.cpp
  - code/init.cpp
  - code/scenario.cpp
---

A script lists the missions of a [team](/systems/ai-team-production/#what-a-team-does). The team executes them one after the other:

```ini title="ai.ini"
[ScriptTypes]
; after the original entries
500=FACTORYSCRIPT       ; example script

[FACTORYSCRIPT]
Name=Attack factories
0=0,6                   ; attack factories until there are no more
1=49,0                  ; success, for the AI trigger
2=0,1                   ; attack everything else
```

| Part | In `0=0,6` | What to enter |
| --- | --- | --- |
| Number of the line | `0` | `0` to `49`. Other lines are ignored |
| Mission | `0` | Number of the [mission](/mapping/missions/), here [Attack](/mapping/missions/tmission-attack/) |
| Argument | `6` | What it means depends on the mission. Here, it is a [category of targets](/reference/enums/quarry/) |

- Every line needs both numbers. If a mission has no argument, enter `0`.
- Number the lines without gaps. The mission [Jump to line](/mapping/missions/tmission-loop/) only counts lines that exist, starting with `1`, so a gap makes it jump to a different line than you expect.
- Only use the missions `0` to `52`. With any other number, the team doesn't go on after this line.
- An ID can have up to 23 characters. It can't be `none` or `<none>`.
- The label in front of the `=` in `[ScriptTypes]` has to be different for each entry in one file.

## Several files

The game first loads `ai.ini`, then `aifs.ini` with Firestorm, then the map. A later file can add scripts or change existing ones.

To change one, list its ID in `[ScriptTypes]` of the later file again and add its section. **Repeat all missions**, even if you only want to change one, because the section replaces all missions that an earlier file set for this script.
