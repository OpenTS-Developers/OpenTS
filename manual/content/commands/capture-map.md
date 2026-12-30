---
command_id: launch:capture-map
---

Always set the file for the picture too, with [`-CAPTUREOUT`](/using/command-line/#capture-output):

```text title="Command Prompt"
Game.exe -CAPTUREMAP=mymap.map "-CAPTUREOUT=C:\Pictures\mymap.png"
```

This works for a map in the game's folder or one of its [other folders](/formats/opents-ini/#folders). Otherwise, enter the full path. If a path has spaces, put the whole option in quotes.

The picture shows the playable area ([`LocalSize`](/keys/localsize/)) without shroud. For a mission, it includes the units and buildings of all houses. For a multiplayer map, it only includes units and buildings of `Neutral` and `Special`, and no players. To draw the whole map or add players, use [`-CAPTURE`](/using/command-line/#capture).

The game doesn't open a window, so wait a moment for the picture. If there is none, the reason is in the Command Prompt and in the [debug log](/using/debug-logging/). All [errors](/formats/capture-ini/#result) are explained with the settings.
