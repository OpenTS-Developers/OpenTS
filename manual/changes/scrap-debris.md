---
title: Allow clients and missions to turn on other explosion animations with ScrapMetal
category: feature
release: 0.2.0
targets:
- type: key
  id: ScrapExplosion
  effect: added
- type: key
  id: ScrapMetal
  effect: added
- type: format
  id: spawn-ini
  effect: changed
- type: format
  id: save-games
  effect: changed
credit: [ZivDero, Rampastring]
---

With `ScrapMetal=yes` in `[Settings]` of [`spawn.ini`](/formats/spawn-ini/), destroyed vehicles, aircraft and buildings play the animations from their [`ScrapExplosion`](/keys/scrapexplosion/) instead of those from `Explosion`. Without a `ScrapExplosion`, they still use `Explosion`, so you can add the new lists step by step.

In campaign missions, `spawn.ini` has no effect on this. Set [`ScrapMetal`](/keys/scrapmetal/) in `[SpecialFlags]` of the map instead.
