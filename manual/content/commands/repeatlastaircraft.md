---
command_id: RepeatLastAircraft
---

Orders another aircraft of the type that the player built last, like a click on its [cameo](/systems/sidebar/#clicks). If something is already being built, the new one is added to the [build queue](/systems/production/#build-queue), if there is space and its [`BuildLimit`](/keys/buildlimit/) allows it. If this type is on hold, its production continues instead.

An aircraft only counts as built when it has left the factory, not while it is in the queue. If its cameo is no longer on the sidebar, the hotkey has no effect.
