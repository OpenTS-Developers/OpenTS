---
format_id: tutorial-ini
title: TUTORIAL.INI
summary: "The texts that triggers show at the top of the screen."
kind: file
source_files:
- code/tutorial.cpp
- code/init.cpp
- code/scenario.cpp
- code/taction.cpp
related:
- type: action
  id: TACTION_TEXT_TRIGGER
- type: key
  id: MessageDelay
- type: format
  id: opents-ini
filenames:
- TUTORIAL.INI
---

The trigger action [Text Trigger...](/mapping/actions/taction-text-trigger/) shows a text by its number. For a new mission, put the texts into the map, so that you don't have to change `tutorial.ini`:

```ini title="map file"
[Tutorial]
120=Hold the bridge until the transports arrive.
121=The transports are here!

[Actions]
HELLO=1,11,0,120,0,0,0,0,A ; example trigger, 120 is the number of the text
```

The section works the same way in `tutorial.ini`, whose texts are available in all maps. If both contain the same number, the text from the map is used. This only affects this map, not the next mission.

- The number has to be a whole number. The game skips other lines and writes `Tutorial: 120a is not a line number and was skipped.` to the debug log.
- A line without a text is ignored, so a map can't remove a text from `tutorial.ini` this way.
- If a text doesn't exist, the action shows nothing.
- For texts specific to a mission, put `[Tutorial]` in the map itself. Don't put it in a rules file, including the mission's own rules file, such as `mymap1.ini`.

The game reads `tutorial.ini` once when it starts, so restart it after changing the file. You can choose another file with [`Tutorial`](/formats/opents-ini/#the-files-it-reads) in `opents.ini`.
