---
title: Fix Construction Yards being ignored unless they are first in BuildConst
category: fix
release: 0.2.0
targets:
- type: key
  id: BuildConst
  effect: changed
- type: system
  id: production
  effect: changed
- type: system
  id: superweapons
  effect: changed
- type: system
  id: ai-base-building
  effect: changed
credit: [ZivDero, AlexB]
---

Only the first building in [`BuildConst`](/keys/buildconst/) counted as a Construction Yard. Now all of them do. This fixes several problems with the others:

- An AI that only had one of them didn't build anything, and a player didn't get the low power warning.
- They could build for any country. Now they follow the same [rule for owners](/systems/production/#owners) as the first one, unless [`MultiMCV=yes`](/keys/multimcv/) is set.
- When a player lost a Construction Yard because it was captured, the building that they were placing was canceled if they had no Construction Yard of the first type left. Now it is only canceled if they have none at all.
- The AI didn't treat a vehicle that deploys into one of them as an MCV. Now it looks for a place and deploys it, and its ion cannon uses the [value of an MCV](/systems/superweapons/#ai-ion-cannon-targets) for it.
- The deploy cursor of their MCVs checked the wrong cells. Now the no-deploy cursor appears where there isn't enough room.

The [base plan](/systems/ai-base-building/#base-plan) of the AI now starts with a Construction Yard from the list that its country can own. A `Prerequisite` that is any Construction Yard from the list no longer stops the AI from planning a building.

If the country of the AI can't own any power plant from [`BuildPower`](/keys/buildpower/), the plan now has no power plant at this point, where it used to have an empty entry. A plan with fewer than three buildings now works, while the game used to read invalid data after its end.

AlexB is credited for the ts-patches bundle that first read this list whole.
