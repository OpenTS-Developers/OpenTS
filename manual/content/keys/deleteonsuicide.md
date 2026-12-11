---
key: DeleteOnSuicide
summary: Removes the firer of a Suicide weapon outright, instead of damaging it.
see_also: [Suicide]
when_omitted:
  kind: value
  value: "no"
---

`DeleteOnSuicide=yes` removes the firer from the game outright instead of the damage that [`Suicide=yes`](/keys/suicide/#scope-weapontype) deals. It has no effect on a weapon without `Suicide=yes`.

The removal has none of the usual death effects: no explosion, survivors, debris, or death animation.
