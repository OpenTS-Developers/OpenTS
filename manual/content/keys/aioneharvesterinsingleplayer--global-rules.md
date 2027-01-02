---
key: AIOneHarvesterInSingleplayer
scope: global-rules
label: Global setting
summary: Defines whether the AI builds no more than one harvester per refinery in campaign missions.
section: ai-base-building#harvesters
see_also: ["AIHarvestersPerRefinery"]
when_omitted:
  kind: value
  value: "yes"
---

Has no effect in skirmish games.
In a campaign, if this setting is set to `no`, the game falls back to producing harvesters based on [AIHarvestersPerRefinery](/keys/aiharvestersperrefinery/)  values.
