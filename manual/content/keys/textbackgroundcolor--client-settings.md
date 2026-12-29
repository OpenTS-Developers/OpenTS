---
key: TextBackgroundColor
scope: client-settings
label: Player settings
summary: Color behind the letters of chat and other messages at the top of the screen.
section: chat#messages
see_also: [MessageDelay, IncomingMessage]
when_omitted:
  kind: value
  value: "12"
---

Enter the number of a color in the palette, up to `255`. `12` is black. With `0`, there is no background.

The color fills a box behind each letter, including those of a message that the player is typing.
