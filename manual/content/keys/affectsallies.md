---
key: AffectsAllies
summary: Whether the warhead takes deals damage to objects whose owner counts the source as an ally.
see_also: [Verses, Webby, "system:warheads"]
when_omitted:
  kind: value
  value: "yes"
---

`AffectsAllies=no` stops the warhead from taking strength off an object whose owner counts the damage's source as an ally. The source is the object credited with the damage, such as the firer of a shot or the object a blast is credited to. Damage from a source the object's owner does not count as an ally is unaffected, and so is damage that names no source.

```ini title="rules.ini"
[SomeWarhead] ; example WarheadType
AffectsAllies=no
```

The setting discards the strength change completely, including [forced damage](/systems/warheads/#what-the-target-loses) and a negative [`Damage=`](/keys/damage/#scope-weapontype) that would restore strength. An object's own house counts itself as an ally, so a blast credited to an object deals nothing to it. Only structures, vehicles, infantry and aircraft are tested; the setting changes nothing for a tree or a veinhole monster.

The warhead's other effects are unchanged: a blast still craters the ground and drops walls, and a [`Webby=yes`](/keys/webby/) warhead still webs allied infantry. [Warheads and damage](/systems/warheads/#damage-from-an-allied-source) gives the full rule.
