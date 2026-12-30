---
title: 'Fix "Restate Briefing" showing an empty page in custom missions'
category: fix
release: 0.1.0
targets: []
credit: [ZivDero]
---

"Restate Briefing" in the menu now shows the same [briefing](/systems/campaign-progression/#briefing-text) as at the start of the mission, even after loading a saved game. Before, it only used `mission.ini`, so the page was empty if the mission wasn't in this file.
