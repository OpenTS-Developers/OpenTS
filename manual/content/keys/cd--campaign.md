---
key: CD
scope: campaign
label: Campaigns
section: campaign-progression#new-campaigns
see_also: ["Scenario", "FinalMovie", "RequiredAddon"]
when_omitted:
  kind: value
  value: "-1"
---

The game never asks for a disc. The number determines the movie before the first mission and the pictures on the loading screen of all missions:

| Value | Movie | Pictures |
| --- | --- | --- |
| `-1` | `INTR-1.VQA` | GDI |
| `0` | `INTR0.VQA` | GDI |
| `1` | `INTR1.VQA` | Nod |
| `2` or more | none | GDI if [`Scenario`](/keys/scenario/#scope-campaign) contains `GDI`, otherwise Nod |

If the file of the movie is missing, `INTRO.VQA` is played instead. So set `CD=2` if the campaign should have no movie before the first mission. These movies don't have to be in the `[Movies]` list.
