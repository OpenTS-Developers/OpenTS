---
key: SuspendPriority
summary: Teams with a lower Priority lose their units when the AI's base is attacked.
section: base-attacked#paused-teams
see_also: [Priority, SuspendDelay]
when_omitted:
  kind: value
  value: "20"
---

With a low number such as `1`, teams normally keep their units. Then only units without a team, and teams with [`IsBaseDefense=yes`](/keys/isbasedefense/#scope-teamtype), defend the base.
