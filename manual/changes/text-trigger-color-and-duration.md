---
title: Allow Text Trigger to set the color and display time of its text
category: feature
release: 0.3.0
targets:
- type: action
  id: TACTION_TEXT_TRIGGER
  effect: changed
credit:
- JoyfulShush
- ZivDero
---

In the trigger action [Text Trigger](/mapping/actions/taction-text-trigger/), the first two of the four fields after the number of the text are now used. The first is the position of the color in `[Colors]` of the rules, counted from `0`, and the second is the time in seconds. If both are `0`, the text still has the first color and is visible for the time in [`MessageDelay`](/keys/messagedelay/).

ZivDero wrote the version for Vinifera that this is based on.
