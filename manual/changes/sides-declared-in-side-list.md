---
title: The list of sides determines the side of a country, and has to contain every side
category: fix
release: 0.2.0
targets:
- type: key
  id: Side
  scope: housetype
  effect: changed
- type: key
  id: Side
  scope: themes
  effect: changed
- type: key
  id: SpeechSide
  effect: changed
- type: format
  id: rules-registries
  effect: changed
breaking: true
migration:
- Add every side to `[Sides]` in `rules.ini`, with its countries after the `=`. If a list there contains the name of another side, replace it with the countries of that side.
- Move a country to another side in `[Sides]` if it is already listed there and should change its side. Its own `Side` no longer replaces the list.
credit: [ZivDero]
---

If a country is listed under [`[Sides]`](/formats/rules-registries/#sides) in `rules.ini`, its own [`Side`](/keys/side/#scope-housetype) no longer has any effect. For example, several original missions such as `gdi10b.map` have `Side=GDI` in the section `[Nod]`. This no longer moves Nod to the side of GDI.

If `Side` of a country or a music track, or [`SpeechSide`](/keys/speechside/) of a mission, contains a side that isn't in `[Sides]`, it is now ignored, and the debug log mentions it. Before, the game created this side.

The lists in `[Sides]` can now only contain countries. The name of a side used to add all countries of that side. Now it only adds the country with the same name, if there is one.
