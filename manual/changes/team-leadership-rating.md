---
title: Add LeadershipRating to choose which unit leads an AI team
category: feature
release: 0.3.0
targets:
- type: key
  id: LeadershipRating
  effect: added
credit:
- ZivDero
---

The unit with the highest [`LeadershipRating`](/keys/leadershiprating/) leads its team once it is with the others, and [chooses the targets](/systems/ai-team-production/#choosing-targets) on attack and patrol missions. The default is `5`.
