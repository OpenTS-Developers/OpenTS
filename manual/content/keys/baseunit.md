---
key: BaseUnit
summary: The MCVs that players can start with in skirmish and multiplayer.
section: starting-forces#starting-units
see_also: ["system:crates", DeploysInto]
when_omitted:
  kind: value
  value: none
---

Everyone gets the first vehicle in the list that has their country in its [`Owner`](/keys/owner/). If there is none, they get the first one in the list.

List the MCVs of all sides, because the list is also important after the start:

- With Short Game, a player without buildings isn't [defeated](/systems/leaving-a-match/#defeat) as long as they still have an MCV from this list.
- With Bases, a player who has lost the base can get one [from a crate](/systems/crates/#money-and-vehicles).
- The hotkey [Center Base](/commands/centerbase/) goes to one of them if the player has no buildings.

To remove the list from an earlier rules file, enter `none`. An empty `BaseUnit` doesn't remove it.

:::caution
Without a `BaseUnit`, nobody gets an MCV. With Short Game, everyone who has no buildings on the map then loses immediately.
:::
