---
key: FinalMovie
summary: The movie at the end of a campaign, before the credits.
section: campaign-progression#new-campaigns
see_also: ["Scenario", "Description", "CD", "EndOfGame"]
when_omitted:
  kind: value
  value: none
---

Enter the name from the [`[Movies]` list](/formats/vqa/#registering-a-movie), without the extension. The movie only plays if the last mission has [`EndOfGame=yes`](/keys/endofgame/), but not [`OneTimeOnly=yes`](/keys/onetimeonly/).

If another battle file already sets a movie for the campaign, `<none>` or an empty value doesn't remove it.
