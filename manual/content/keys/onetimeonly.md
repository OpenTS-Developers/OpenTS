---
key: OneTimeOnly
summary: Returns to the menu after this mission, without the final movie and the credits.
section: campaign-progression#last-mission
see_also: [EndOfGame, SkipMapSelect, NextScenario]
when_omitted:
  kind: value
  value: "no"
---

If a client started the game, the game closes instead of returning to the menu.

If you want to see the final movie and the credits, don't set it together with [`EndOfGame=yes`](/keys/endofgame/).
