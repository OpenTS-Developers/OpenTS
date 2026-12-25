---
key: PlacementDelay
summary: Minutes a computer house waits before trying again when an object it finished cannot leave yet.
see_also: ["system:ai-base-building", "AISharedQueues"]
when_omitted:
  kind: value
  value: ".05"
---

```ini title="rules.ini"
[General]
PlacementDelay=.25 ; a quarter of a minute, or 225 game frames
```

The value is truncated to whole game frames.

The wait applies only to a computer house. A player's finished object that cannot leave yet [tries again every game frame](/systems/production/#leaving-the-factory).

When a computer house's finished object tries to leave a factory, one of three things happens:

- It leaves, and the house counts it as built.
- A temporary blockage stops it. A vehicle or infantryman then tries the house's [other factories that could build it](/systems/production/#leaving-the-factory), nearest first, passing over any that is building an object or holding a finished one of its own. If none lets it out, and always for a structure, the object waits this long before trying again.
- It cannot leave at all, and its production is abandoned and refunded at once.

Each production waits on its own. When a waiting production is canceled, the next production at that factory starts without the remaining wait.

In a slot that [`AISharedQueues`](/keys/aisharedqueues/) lists, the wait holds up the whole slot. It also starts when no switched-on factory of the house can let the object out. See [Computer production](/systems/production/#computer-production).

A temporary blockage is one of these:

- A vehicle or infantry waits while the previous object is still leaving a structure that lets out one at a time, such as a barracks.
- A vehicle waits while its war factory is still unloading the previous vehicle.
- A vehicle or infantry waits while every cell beside the structure that it could leave onto is taken, as when other objects stand all around a barracks.
- A structure waits while [allied vehicles, infantry or aircraft stand on its foundation](/systems/ai-base-building/#clearing-the-site).
