---
key: Name
scope: themes
label: Music tracks
summary: The title of the track in the sound options.
section: music#new-tracks
see_also: [Length, Normal]
when_omitted:
  kind: value
  value: ""
  note: The track has no title in the list.
---

The hotkeys for the [next](/commands/nexttheme/) and [previous](/commands/prevtheme/) track also show it. Enter the title itself, because the game doesn't look it up in the string table. It can have at most 63 characters.

The title must not contain the ID of a track further down in the list, or [that track is missing](/formats/theme-ini/#track-list).
