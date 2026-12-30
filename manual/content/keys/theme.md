---
key: Theme
summary: Music track that is played first in a mission or match.
section: mission-settings#basic-settings
see_also: [Action, Intro]
when_omitted:
  kind: value
  value: "No theme"
---

Enter the ID of the track from [`theme.ini`](/formats/theme-ini/). After it, the game goes on with the [next track](/systems/music/#playlist), and without `Theme`, the playlist starts immediately.

In a mission that shows the briefing as text, the track already starts there. When the mission begins, the next track follows. If the track from `Theme` is set to [`Repeat`](/keys/repeat/), it goes on instead. In a mission with an [`Action`](/keys/action/#scope-scenarios) movie, the track from `Theme` plays again after the movie.
