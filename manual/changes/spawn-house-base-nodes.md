---
title: Allow skirmish and multiplayer maps to contain base plans for the AI
category: feature
release: 0.2.0
targets:
- type: key
  id: UseMPAIBaseNodes
  effect: added
- type: system
  id: ai-base-building
  effect: changed
- type: key
  id: NodeCount
  effect: changed
- type: format
  id: scenario-objects
  effect: changed
credit:
- ZivDero
- Rampastring
- CCHyper
---

With [`UseMPAIBaseNodes=yes`](/keys/usempaibasenodes/) in `[Basic]` of a skirmish or multiplayer map, the AI builds the [base plan from the map](/systems/ai-base-building/#base-plans-in-maps). The sections `[Spawn1]` to `[Spawn8]` contain a plan for each starting position.

On these maps, the AI builds its base [like in a mission](/systems/ai-base-building/#map-plan-rules): it doesn't add power plants, doesn't sell its base to raise money, and rebuilds a destroyed base defense at the same place. Nothing changes on maps without this setting.

Rampastring and CCHyper are credited for this feature in Vinifera, which this one is based on.
