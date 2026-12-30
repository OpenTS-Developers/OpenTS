---
key: IsScoreShuffle
summary: Plays the music tracks of the playlist in random order. This is Shuffle in the sound options.
section: music#sound-options
see_also: [IsScoreRepeat, ScoreVolume]
when_omitted:
  kind: value
  value: "yes"
---

With `no`, the tracks play in the order of the [list in `theme.ini`](/formats/theme-ini/#track-list). Every mission and match then starts with the first track of the playlist again, unless the map has a [`Theme`](/keys/theme/).
