---
key: Side
scope: multiplayer-settings
label: Multiplayer settings
summary: Country that is selected when the player opens the menu for a skirmish or LAN game.
section: game-options#player-profile
see_also: ["Handle", "Color"]
when_omitted:
  kind: context-dependent
  note: The first country in the rules, until the player chooses another one.
---

Enter the section name of the country or its `Name`, not a number. The country needs [`Multiplay=yes`](/keys/multiplay/). Otherwise the menus show the first country in their list, but in a LAN game the player can still get the wrong one until they choose a country again.
