---
command_id: NextObject
---

Selects the player's next vehicle, infantry unit or aircraft and moves the view to it. Everything else is deselected. After the last one, it starts again with the first. Buildings and units with [`Selectable=no`](/keys/selectable/) are skipped.

The order depends on where the units are, so it can change when they move. [Previous Object](/commands/previousobject/) goes through them in the other direction.
