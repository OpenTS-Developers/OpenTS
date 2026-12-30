---
key: DropPod
summary: Animations on the ground where a drop pod lands.
section: drop-pods#artwork
see_also: [Droppod, AtmosphereEntry, DropPodPuff]
when_omitted:
  kind: value
  value: ""
---

:::danger
Set at least one animation, or the game crashes when the first drop pod lands.
:::

Which one is shown depends on the side that the pod comes from. The first is for pods from the right side of the screen, which is the usual one. The second is for pods from the left, which mostly come near the right and bottom edges of the playable area. The third and fourth are only for rare cases, usually in the corners of the map. Use the same animations there. Any others are never used.

One animation is enough: if the list has fewer than four, the game starts again with the first one.
