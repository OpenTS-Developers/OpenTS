---
key: Name
scope: aitriggertype
label: Types in the rules
summary: The name that players see for a unit, building, superweapon or country.
section: [sidebar#cameos, sidebar#names-on-the-map]
see_also: [Multiplay, SidebarCameoText]
when_omitted:
  kind: value
  value: "the type's section name"
---

The name can have up to 48 bytes, and the rest is cut off. A letter with an accent uses at least two. If players can choose the unit for their [dropships](/systems/mission-settings/#dropship-loadout) before a mission, use at most 33 bytes, or the game can crash.

Don't use an `@`: it [starts a new line](/formats/ini-syntax/#line-breaks-in-text) in tooltips, but the cameo shows it as it is.

To translate the names, put the sections with their new `Name` into [`langfs.ini`](/using/configuration-files/#translations).

In maps and other settings, always use the ID, because many settings don't accept the name.

The names of countries with [`Multiplay=yes`](/keys/multiplay/) appear in the lists where players choose their country. Don't use the ID of another country as the name: settings such as [`Owner`](/keys/owner/) accept both, so they could use the wrong country.

Weapons have no name: `Name` has no effect on them.
