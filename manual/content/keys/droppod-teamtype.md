---
key: Droppod
summary: Lands a reinforcement team of infantry in drop pods.
section: drop-pods#teams-in-drop-pods
see_also: [DropPod]
when_omitted:
  kind: value
  value: "no"
---

With a single vehicle or aircraft in the [`TaskForce`](/keys/taskforce/), the whole team arrives without drop pods, like any other reinforcements.

If the TeamType has no [`Waypoint`](/keys/waypoint/) and the trigger action doesn't set one either, the team usually doesn't arrive.

It only works for reinforcements from trigger actions. Teams that the AI builds never use drop pods.

Write the key with a small second `p`: `DropPod=yes` has no effect on a TeamType.
