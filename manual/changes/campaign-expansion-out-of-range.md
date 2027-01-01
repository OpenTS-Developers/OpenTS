---
title: Fix campaigns with an unknown expansion number appearing in the menu
category: fix
release: 0.2.0
targets:
- type: key
  id: RequiredAddon
  scope: campaign
  effect: changed
credit:
- ZivDero
---

The menu no longer lists a campaign if its [`RequiredAddon`](/keys/requiredaddon-campaign/#scope-campaign) in the battle file isn't `-1`, `0` or `1`. With some other numbers, such as `32` and `33`, the campaign was listed while Firestorm was running.
