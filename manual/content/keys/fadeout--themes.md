---
key: FadeOut
scope: themes
label: Global setting
summary: How long a music track takes to fade out, in seconds of real time.
section: music#track-changes
see_also: [CrossFade]
when_omitted:
  kind: value
  value: "1.5"
---

With `0`, the old track stops immediately. If [`CrossFade`](/keys/crossfade/) is above `0`, tracks that replace each other use that time instead.

`FadeOut` also applies when the music stops, such as at the end of a mission or when the player presses Stop in the sound options.

Tracks that the player starts from the list or with a hotkey, and the tracks of the menus, cut off the old one without a fade.
