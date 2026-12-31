---
title: Fix silent sounds in formats other than 22050 Hz, 16-bit mono
category: fix
release: 0.2.0
targets:
- type: format
  id: aud
  effect: changed
credit:
- ZivDero
---

A sound with another sample rate or bit depth, or in stereo, wasn't played, and the sound channel that it used was silent for all later sounds. Now these sounds are played correctly.
