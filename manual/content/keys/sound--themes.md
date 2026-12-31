---
key: Sound
scope: themes
label: Music tracks
summary: The audio file of the track, without the extension.
section: music#new-tracks
see_also: [Name, Volume]
when_omitted:
  kind: computed
  note: The ID of the track.
---

The game looks for a file with this name as `.WAV`, `.OGG`, `.FLAC`, `.MP3` and `.AUD`, in this order, and uses the first one that it can play. Don't enter the extension: with `Sound=CONVOY.OGG`, the game finds no file, and the track isn't available.

Several tracks can use the same file, for example with a different [`Volume`](/keys/volume/#scope-themes) or for different sides.
