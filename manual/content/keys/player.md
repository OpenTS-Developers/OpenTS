---
key: Player
summary: Country that the player has in a mission.
section: mission-settings#basic-settings
see_also: [SpeechSide, NextScenario, Theater]
when_omitted:
  kind: computed
  note: "The first country in the rules."
---

Enter the ID of the country, such as `GDI`, or its [`Name`](/keys/name/).

:::danger
The country has to be one of those in [`[Houses]`](/systems/mission-settings/#mission-houses) of the map, or the game crashes when the mission starts.
:::
