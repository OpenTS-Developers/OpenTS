---
key: Unsellable
summary: Prevents players from selling the building.
section: production#selling
when_omitted:
  kind: value
  value: "no"
---

The AI can still sell it, and so can the trigger action [Sell building](/mapping/actions/taction-sell-attached/).

It also works for walls. If several types of walls have the same [`ToOverlay`](/keys/tooverlay/), only the setting of the first one in `[BuildingTypes]` is used. Players can still place a gate or wall tower on such a wall, but then the wall stays under it.

It has no effect on [upgrades](/keys/powersupbuilding/). Set it on the building that they are placed on.
