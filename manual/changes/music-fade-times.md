---
title: Add settings for how music tracks fade out and overlap
category: feature
release: 0.2.0
targets:
- type: key
  id: FadeOut
  effect: added
- type: key
  id: CrossFade
  effect: added
- type: system
  id: music
  effect: changed
credit: [ZivDero, CCHyper]
---

There are two new settings in `[General]` of `theme.ini`. [`FadeOut`](/keys/fadeout/) sets how long a track takes to fade out. With [`CrossFade`](/keys/crossfade/), a new track that replaces the current one starts immediately and gets louder while the old one fades out.

CCHyper is credited for the settings `FadeOutSeconds`, `CrossFading` and `CrossFadeSeconds` in Vinifera, which these are based on.
