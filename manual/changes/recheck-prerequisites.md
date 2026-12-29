---
title: Allow cameos to disappear when the player loses a prerequisite
category: feature
release: 0.2.0
targets:
- type: key
  id: RecheckPrerequisites
  effect: added
- type: system
  id: sidebar
  effect: changed
credit: [ZivDero]
---

With [`RecheckPrerequisites=yes`](/keys/recheckprerequisites/) in `[General]`, a cameo is removed from the sidebar when the player no longer meets the [tech level](/systems/production/#tech-level) or [prerequisites](/systems/production/#prerequisites), for example because a building was destroyed. For buildings, this also applies to the [owners](/systems/production/#owners). Production is canceled too, including all copies in the queue and a finished building that hasn't been placed.

Without this setting, the cameo stays in the sidebar when a prerequisite is lost.
