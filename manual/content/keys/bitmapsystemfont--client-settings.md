---
key: BitmapSystemFont
scope: client-settings
label: Player settings
summary: Uses the old Windows bitmap font for lists, text fields and tooltips in the menus.
section: game-options#detail-and-text
when_omitted:
  kind: value
  value: "yes"
---

Set it to `no` if a translation needs letters that the bitmap font doesn't have, such as Hebrew ones. They are shown as `?` otherwise.

It only makes a difference while the picture isn't [scaled](/systems/game-options/#scaling). Otherwise, the game always uses the TrueType font. Buttons and most other texts have the game's own fonts.
