---
title: Fix AI triggers using the player's units for teams
category: fix
release: 0.2.0
targets:
- type: system
  id: ai-team-production
  effect: changed
- type: action
  id: TACTION_BEGIN_AI_TRIGGERS
  effect: changed
credit: [ZivDero, Rampastring]
---

[AI triggers](/systems/ai-team-production/#ai-triggers) could be turned on for the house of a player, for example with the action [AI triggers begin...](/mapping/actions/taction-begin-ai-triggers/). The house then created teams from them and took the player's units for these teams. Now only the AI uses AI triggers. Teams that the triggers of a map create work as before.

Rampastring is credited for the Vinifera fix that this follows.
