---
key: AIRepairBaseNodes
scope: global-rules
label: Global setting
summary: Lets the AI repair the buildings that it builds during a mission.
section: ai-base-building#ai-building-repair
see_also: ["system:repair"]
when_omitted:
  kind: value
  value: "no"
---

Buildings from the action [Create Building At...](/mapping/actions/taction-create-building-at/) are included, unless the action forces the placement.

In skirmish and multiplayer, the AI repairs its buildings regardless of this setting.
