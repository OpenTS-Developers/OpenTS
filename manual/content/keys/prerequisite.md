---
key: Prerequisite
summary: The buildings that a player needs before they can build this unit or building.
section: production#prerequisites
when_omitted:
  kind: value
  value: ""
---

A building counts from the moment it is placed, and also while it is switched off. Captured buildings count too. Buildings with [`DontScore=yes`](/keys/dontscore/) don't count.

A misspelled name, or one with a space after the comma, is ignored.

To remove the prerequisites in a map or a later file, set `Prerequisite=none`. An empty value changes nothing.

An upgrade only counts while it is on the newest of all the player's buildings that are switched on. So players lose the prerequisite when they place another building.

The AI doesn't need the prerequisites to build units, but it normally follows them when it [plans its base](/systems/ai-base-building/).
