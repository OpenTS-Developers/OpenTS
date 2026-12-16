---
key: Helipad
summary: Lets a BuildingType accept an aircraft as a docking target.
see_also: ["system:ai-base-building"]
when_omitted:
  kind: value
  value: "no"
---

A helipad accepts allied aircraft once construction and the buildup animation finish. A pad that is switched off or being sold refuses aircraft. If the structure also sets [`UnitRepair=yes`](/keys/unitrepair/), the depot's [docking rules](/systems/repair/#docking) take precedence.

A plain pad neither repairs a docked aircraft nor restores its ammunition. Repair comes from `UnitRepair=`, and ammunition from [`UnitReload=`](/keys/unitreload/). The stock pads set `UnitReload=yes`.

The enter cursor appears even over a busy pad as long as it carries no cargo. If the pad is already in radio contact with another object, the aircraft looks for a free pad of a type listed in [`Dock=`](/keys/dock/). If it finds none, it looks for a clear landing spot. An empty carryall ordered onto a pad lands at ground level.

A [`FreeUnit=`](/keys/freeunit/) aircraft handed out by a pad stays docked on it.

While [the base plan is assembled](/systems/ai-base-building/#building-the-plan), a computer house adds a type with this flag one to three extra times, so its plan holds two to four of that pad.
