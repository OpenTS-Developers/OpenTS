---
title: Players see their own chat messages, and messages have a background
category: feature
release: 0.2.0
targets:
- type: key
  id: TextBackgroundColor
  effect: added
credit: [ZivDero, Iran, dkeeton, CCHyper, tomsons26]
---

In multiplayer, players now see each [message](/systems/chat/) that they send in the same form as the recipients see it. There is now a space after the name: `Name: text`, not `Name:text`.

The messages at the top of the screen, and the one that the player is typing, now have a background. [`TextBackgroundColor`](/keys/textbackgroundcolor/) in `[Options]` of `sun.ini` sets its color, as a number in the palette.

Iran adapted the code from Red Alert to show players their own messages. dkeeton wrote the background. CCHyper and tomsons26 are credited for the Vinifera versions of both.
