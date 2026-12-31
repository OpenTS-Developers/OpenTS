---
title: Animations now do their damage with their own Warhead
category: fix
release: 0.3.0
targets:
- type: key
  id: Warhead
  scope: animtype
  effect: changed
- type: key
  id: FlameDamage2
  effect: changed
- type: system
  id: animations
  effect: changed
breaking: true
migration:
- Remove `Warhead` in `art.ini` from each animation that does `Damage` while it plays, if it should still use `FlameDamage2`.
credit:
- ZivDero
---

Animations that do [`Damage`](/keys/damage/#scope-animtype) while they play, such as fires, ignored their [`Warhead`](/keys/warhead/#scope-animtype) and used [`FlameDamage2`](/keys/flamedamage2/) instead. Now they only use it if they have no `Warhead`.

This is based on ZivDero's version for Vinifera.
