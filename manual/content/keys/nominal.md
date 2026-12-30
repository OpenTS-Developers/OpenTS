---
key: Nominal
summary: Shows the name of a unit or building on the map to all players. Otherwise, enemies only see a general name such as "Enemy Unit".
section: sidebar#names-on-the-map
see_also: [Technician, Crewed, Invisible]
when_omitted:
  kind: value
  value: "no"
---

To show the name of a single building in a map, use [Show real name](/formats/scenario-objects/#buildings) in its line in `[Structures]` instead.

If infantry with `Nominal=yes` comes out of a building that was sold or destroyed, its name is normally "Technician" instead of its `Name`.
