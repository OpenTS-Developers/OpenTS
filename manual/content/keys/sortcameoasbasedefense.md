---
key: SortCameoAsBaseDefense
summary: Sorts the cameo of a building with those of the base defenses.
section: sidebar#cameo-order
see_also: ["SidebarSorting"]
when_omitted:
  kind: inherited
  note: "Uses the value of [`IsBaseDefense`](/keys/isbasedefense/#scope-buildingtype)."
---

Set it to `no` if a building has `IsBaseDefense=yes` for the AI, but players should find it with the normal buildings. It has no effect on walls or gates.

This is a [resetting key](/formats/ini-syntax/#resetting-keys). Repeat it in every rules file or map that has the section of the building, or it is reset to the value of `IsBaseDefense`.

To let players build base defenses at the same time as other buildings, use [`ProductionCategory`](/keys/productioncategory/) instead.
