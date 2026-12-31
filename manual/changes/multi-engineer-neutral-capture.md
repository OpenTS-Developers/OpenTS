---
title: One engineer captures neutral buildings, even with Multi Engineer
category: balance
release: 0.2.0
targets:
- type: system
  id: capture
  effect: changed
credit: [ZivDero, Rampastring]
---

With the game option [Multi Engineer](/systems/capture/#multi-engineer), a single engineer now captures a building of `Neutral` regardless of its health, if it has [`Capturable=yes`](/keys/capturable/). Before, the engineer only damaged it if its health was higher than [`ConditionRed`](/keys/conditionred/), so it took several to capture it. The buildings of enemies are still damaged first if their health is higher than that.
