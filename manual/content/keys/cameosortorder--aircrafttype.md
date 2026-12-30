---
key: CameoSortOrder
scope: aircrafttype
label: Units and buildings
summary: Position of the cameo in the sidebar among others of its type, such as infantry or buildings. Lower numbers come first.
section: sidebar#cameo-order
see_also: ["SidebarSorting"]
when_omitted:
  kind: value
  value: "0"
---

Within its type, if no other cameo has a `CameoSortOrder`, `-1` puts this one first and `1` puts it last.

To put it between two others that both have `0`, set it to `1`, and set all cameos that should come after it to `2`.
