---
key: DropZoneRadius
summary: How far a drop zone flare reveals the map around it, in cells.
section: trigger-springing#drop-zone-flares
see_also: [DropZoneAnim, "system:map-visibility"]
when_omitted:
  kind: value
  value: "4"
---

The value is rounded down, so `4.9` works like `4`. `0` reveals nothing.
