---
enum_id: TalkType
slug: talk-bubble
title: Talk bubble
summary: "Which talk bubble a trigger or team shows above a unit."
representation: integer
bindings:
  key_value_types: []
  scripting_parameter_types: [talk-bubble]
source_files: [code/talk.hh, code/techno.cpp, code/objtype.cpp]
values:
  - { constant: TALK_NONE, value: 0, input: "0", meaning: "Removes the current bubble." }
  - { constant: TALK_1, value: 1, input: "1", meaning: "First frame of `TALKBUBL.SHP`, a normal bubble." }
  - { constant: TALK_QUESTION, value: 2, input: "2", meaning: "Second frame, a question mark." }
  - { constant: TALK_EXCLAMATION, value: 3, input: "3", meaning: "Third frame, an exclamation mark." }
---

You can add your own bubbles as further frames of `TALKBUBL.SHP`: the value `4` shows the fourth frame, and so on. If the file doesn't have this frame, no bubble is visible.

[`TalkBubbleTime`](/keys/talkbubbletime/) sets how long a bubble is visible.
