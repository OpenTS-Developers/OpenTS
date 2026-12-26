---
key: Crew
scope: global-rules
label: Survivor type
see_also: ["system:capture", Crewed, CrewEscape, Technician, Engineer]
when_omitted:
  kind: value
  value: none
---

A [`Crewed=yes`](/keys/crewed/) structure, vehicle or stationary aircraft on the ground uses this type for its ordinary survivors.

A structure uses this type for the survivors released when it is destroyed or sold. [Survivors](/systems/capture/#survivors) covers the structure's count and placement. A vehicle or a stationary aircraft on the ground uses this type for crew that survives its [`CrewEscape`](/keys/crewescape/) roll. [`CrewCount`](/keys/crewcount/) sets how many crew members it can produce, and [CrewEscape](/keys/crewescape/) sets the chance that the roll succeeds.

This key is the type of every survivor that the [survivor type order](/systems/capture/#survivor-types) does not give to the engineer or the technician.

The value does not have to be listed under `[InfantryTypes]`. A name the game does not already know registers a new InfantryType, and a section of that name is still read, because object sections are read after `[General]`. A name with no section of its own gives a type with only engine defaults and no animation sequence, and a survivor of that type crashes the game once it animates.

A side can name its own crew type for the objects of houses acting as its countries. [`Crew`](/keys/crew/#scope-side) covers that scope.

If neither this key nor the owner's side names a crew type, the object skips any survivor that would use it.
