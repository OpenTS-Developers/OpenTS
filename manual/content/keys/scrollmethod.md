---
key: ScrollMethod
summary: How the map scrolls when the player drags with the right mouse button.
section: game-options#scrolling
see_also: [ScrollRate, AutoScroll]
when_omitted:
  kind: value
  value: "0"
---

| Value | While the button is held | Scroll Coasting in the menu |
| --- | --- | --- |
| `0` | The view keeps moving toward the mouse pointer, faster the further the pointer is moved | Checked |
| `1` | The view only moves while the mouse moves, in the same direction | Not checked |
| `2` | Like `1`, but in the opposite direction, as if the player pulled the map | Not in the menu |

When the player closes Game Settings or Game Controls with OK, the game replaces `2` with `1`, so the map scrolls the other way. Numbers other than these three turn off dragging.

With `1` and `2`, the map moves about 12 / ([`ScrollRate`](/keys/scrollrate/) + 1) times as far as the mouse, which is 3 times with the default.
