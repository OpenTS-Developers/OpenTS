---
title: Fix AI teams attacking allies that damage them
category: fix
release: 0.1.0
targets:
- type: system
  id: ai-team-execution
  effect: changed
credit: [ZivDero, Rampastring]
---

When an allied unit damages an AI team that has already started its script, the team now keeps its target and continues to follow its orders. It can still [attack enemies](/systems/ai-team-production/#teams-under-attack) that damage it.

A team that hasn't started yet still gathers again after any damage, even from an ally.
