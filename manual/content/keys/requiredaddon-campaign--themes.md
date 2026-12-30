---
key: RequiredAddon
scope: themes
label: Music tracks
summary: With 1, the track is only in the playlist while Firestorm is running. 0 sets no limit.
section: music#playlist
see_also: [Normal, Side, Scenario]
when_omitted:
  kind: value
  value: "0"
  note: The track is in the playlist with and without Firestorm.
---

It isn't enough that Firestorm is installed. In a campaign, [`RequiredAddOn`](/keys/requiredaddon-scenarios/) in the map determines whether a mission is played with Firestorm.
