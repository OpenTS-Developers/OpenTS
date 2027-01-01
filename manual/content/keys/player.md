---
key: Player
summary: Country that the player has in a mission.
section: mission-settings#basic-settings
see_also: [SpeechSide, NextScenario, Theater]
when_omitted:
  kind: computed
  note: "The first country of the rules that has a house in the mission."
---

Enter the ID of the country, such as `GDI`, or its [`Name`](/keys/name/).

The country gets a house even if it isn't in [`[Houses]`](/systems/mission-settings/#mission-houses) of the map. If neither the rules nor the map list the country, the game uses the default.
