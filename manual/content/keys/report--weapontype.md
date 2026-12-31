---
key: Report
scope: weapontype
label: Weapons
summary: The sound of its shots. If you list several sounds, each unit or building normally uses the same random one for all shots.
section: weapons#firing-effects
see_also: ["Anim", "DropPodWeapon"]
when_omitted:
  kind: value
  value: ""
---

`none` removes the sound.

The weapons of EMP cannons, [jellyfish](/keys/jellyfish/) and [drop pods](/keys/droppodweapon/) use a random sound from the list for each shot. Give them at least one, because without it they play the first sound of `[SoundList]`.
