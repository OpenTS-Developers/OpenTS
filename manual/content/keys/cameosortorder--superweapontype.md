---
key: CameoSortOrder
scope: superweapontype
label: Superweapons
summary: Position of the cameo in the sidebar among the superweapons. Lower numbers come first.
section: superweapons#cameo-and-eva
see_also: ["SidebarSorting"]
when_omitted:
  kind: value
  value: "0"
---

It only works with [`SidebarSorting=yes`](/keys/sidebarsorting/). Superweapons then always come before units, regardless of the number.

Superweapons with the same number appear in the order of `[SuperWeaponTypes]`. To put one before those without a `CameoSortOrder`, use a negative number.
