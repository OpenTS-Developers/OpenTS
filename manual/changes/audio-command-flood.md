---
title: Fix sounds and music not stopping on maps with many ambient sounds
category: fix
release: 0.2.0
targets:
- type: system
  id: sound-effects
  effect: changed
- type: system
  id: music
  effect: changed
credit: [ZivDero]
---

If several ambient or placed sounds were in view, a sound could go on after it was stopped. A music track could also continue instead of fading out, so that the next one didn't start.
