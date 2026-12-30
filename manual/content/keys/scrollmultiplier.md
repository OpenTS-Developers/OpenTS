---
key: ScrollMultiplier
summary: Multiplies the speed at which the map scrolls at the edge of the screen.
section: game-options#scrolling
see_also: [AutoScroll, ScrollRate, ScrollMethod]
when_omitted:
  kind: value
  value: "1"
---

Don't remove this line from your `rules.ini`. Without it, the value is `1`, and the map scrolls much too fast.

`0` turns off scrolling at the edge. With values below `.0625`, the map only starts to scroll after a moment, or not at all if the player has set a slow [`ScrollRate`](/keys/scrollrate/).
