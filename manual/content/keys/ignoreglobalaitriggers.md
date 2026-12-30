---
key: IgnoreGlobalAITriggers
summary: The AI only uses the AI triggers of this map, not the ones from ai.ini and aifs.ini.
section: ai-team-production#ai-triggers
when_omitted:
  kind: value
  value: "no"
---

It works in missions, skirmish and multiplayer. If the map has no AI triggers, the AI creates no teams by itself.

If you still want some of the AI triggers from `ai.ini`, copy their lines into the map.
