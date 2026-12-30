---
key: SoloCrateMoney
summary: Money from a crate in missions, in credits.
section: crates#campaign-crates
when_omitted:
  kind: value
  value: "2000"
---

With `0`, crates give a random amount as in skirmish and multiplayer, which depends on `Money` in [`[Powerups]`](/formats/powerups/) and on [`CrateMoneyBonus`](/keys/cratemoneybonus/). A negative number takes money away from the player.
