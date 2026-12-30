---
title: Fix production not starting if the player has too few credits for the first step
category: fix
release: 0.1.0
targets: []
credit: [ZivDero]
---

If a player orders something without enough credits for the first step, production now starts anyway and continues as the credits come in. Before, it was suspended until the player clicked the cameo again, even when there was enough money.
