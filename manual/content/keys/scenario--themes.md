---
key: Scenario
scope: themes
label: Music tracks
summary: The track is in the playlist from this campaign mission on, counted from 1.
section: music#playlist
see_also: [Normal, Side]
when_omitted:
  kind: value
  value: "0"
---

The first mission of a campaign is normally `1`, and the [number](/systems/campaign-progression/#mission-number) goes up by one when the campaign goes on to the next mission. With `Scenario=3`, the track is in the playlist from the third mission until the end of the campaign.

In skirmish and multiplayer, the setting has no effect.
