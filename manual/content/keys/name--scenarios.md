---
key: Name
scope: scenarios
label: Maps
summary: Name of the mission or map, which also appears in the names of its saved games.
section: mission-settings#basic-settings
see_also: [RequiredAddOn]
when_omitted:
  kind: value
  value: "<none>"
  note: "The name is then the text `<none>`."
---

The name can have up to 43 bytes, and the rest is cut off. Letters such as `é` need two bytes.

In a campaign, the `Name` in [`mission.ini`](/systems/campaign-progression/) replaces it. For maps with [`RequiredAddOn=1`](/keys/requiredaddon-scenarios/), the `Name` in `mission1.ini` replaces it instead.
