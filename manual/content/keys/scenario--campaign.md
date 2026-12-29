---
key: Scenario
scope: campaign
label: Campaigns
summary: The map file of the first mission, including the folder and the extension.
section: campaign-progression#new-campaigns
see_also: ["CD", "Description", "FinalMovie", "NextScenario"]
when_omitted:
  kind: value
  value: ""
  note: The campaign can't be started.
---

For example `GDI1A.MAP`, or `Maps/Missions/GDI1A.MAP` for a file in a folder. If the file can't be read, the game says "Unable to read scenario!" and goes back to the menu.

The name can have up to 27 characters, not counting the folder and the extension. With a longer one, the game can crash.

With a [`CD`](/keys/cd/) of `2` or more, this name also determines the pictures on the loading screen.
