---
key: CrossFade
scope: themes
label: Global setting
summary: How long the old and new music tracks overlap when the music changes, in seconds of real time.
section: music#track-changes
see_also: [FadeOut]
when_omitted:
  kind: value
  value: "0"
  note: The new track starts after the old one has faded out.
---

It only applies when a track replaces another one that is still playing. In the playlist, the next track starts after the last one has ended. Tracks that the player picks cut off the old one immediately.

When the music only stops, it fades out over the time in [`FadeOut`](/keys/fadeout/).
