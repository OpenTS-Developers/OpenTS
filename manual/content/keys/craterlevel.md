---
key: CraterLevel
summary: Size of the crater where a meteor hits the ground, from 0 for none to 4.
section: debris#craters
see_also: [IsMeteor]
when_omitted:
  kind: value
  value: "4"
---

`1` lowers only the cell that the meteor hits. `2` also lowers the cells above, below, left and right of it on the screen, and `3` all eight cells around it. With `4`, the middle gets deeper than the rest. The cells don't always sink evenly.

This setting has no effect on weapons. Their craters depend on the [`Deform`](/keys/deform/) of the warhead.
