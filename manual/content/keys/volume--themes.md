---
key: Volume
scope: themes
label: Music tracks
summary: How loud the track is, from 0 for silent to 1 for full volume. Values above 1 are percentages.
section: music#new-tracks
see_also: [Sound, ScoreVolume]
when_omitted:
  kind: value
  value: "1.0"
---

The value is a share of the music volume that the player has set. `1` is as loud as the file itself, so you can only make a track quieter. To make it louder, change the file.

Be careful with values just above `1`: `1.5` is 1.5%, which is nearly silent. Enter the value without `%`, or it is ignored.
