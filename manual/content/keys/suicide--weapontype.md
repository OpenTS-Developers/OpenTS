---
key: Suicide
scope: weapontype
label: Weapons
summary: The unit or building self-destructs instead of firing this weapon.
section: weapons#suicide-weapons
see_also: [DeleteOnSuicide]
when_omitted:
  kind: value
  value: "no"
---

Don't set a negative `Damage` on this weapon. The game then treats vehicles and infantry without another weapon as healers, and they only attack damaged friendly units.
