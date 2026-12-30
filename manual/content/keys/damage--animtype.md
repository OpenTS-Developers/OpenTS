---
key: Damage
scope: animtype
label: Animations
summary: Damage to everything nearby with each frame that it plays. Debris and meteors only deal it when they land.
section: [animations#damage, debris#impact]
when_omitted:
  kind: value
  value: "0.0"
---

Fractions are added up until they are a whole point: with `0.1`, the animation does 1 point of damage about every 10 frames that it plays. There is also 1 extra point at the beginning, so even a very low value does some damage. Debris and meteors ignore fractions, so set at least `1` for them.

An animation on a tree or another terrain object, such as its fire, does five times the damage.

Animations from the trigger actions [Play Anim At](/mapping/actions/taction-play-anim/) and [Drop Zone Flare](/mapping/actions/taction-dz/) do no damage while they play. Debris and meteors still do theirs when they land.
