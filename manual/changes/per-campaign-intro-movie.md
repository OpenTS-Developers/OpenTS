---
title: Fix all campaigns starting with the same introduction movie
category: fix
release: 0.2.0
targets:
- type: system
  id: campaign-progression
  effect: changed
credit: [ZivDero, CCHyper, tomsons26]
---

Before the first mission of a campaign, the game now plays `INTR<n>.VQA`, where `<n>` is the [`CD`](/keys/cd/) of the campaign in `battle.ini`, such as `INTR1.VQA` for `CD=1`. If this file is missing, it plays `INTRO.VQA`. Before, it played `INTRO.VQA` for every campaign, so both original campaigns had the same introduction.

As before, there is no introduction when the mission is restarted, or if `CD` is `2` or higher.

"Intro / Sneak Peek" in the main menu now plays `INTR0.VQA`, or `INTRO.VQA` if there is no `INTR0.VQA`.

CCHyper and tomsons26 wrote the `IntroMovie` setting of Vinifera, which has the same purpose but works differently.
