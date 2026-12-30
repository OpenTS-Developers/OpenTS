---
title: Animations without LoopEnd now use the value of End, which can change loops and charge times
category: fix
release: 0.3.0
targets:
- type: key
  id: End
  effect: changed
- type: key
  id: LoopEnd
  effect: changed
- type: key
  id: Image
  scope: animtype
  effect: changed
- type: key
  id: Theater
  scope: animtype
  effect: changed
- type: key
  id: NewTheater
  scope: animtype
  effect: changed
- type: key
  id: IsFlamingGuy
  effect: changed
breaking: true
migration:
- Set `LoopEnd` in `art.ini` to the number of frames in the SHP on each looping animation that has `End` but no `LoopEnd`, if all passes except the last one should still show the whole SHP.
- Set `LoopEnd` in `art.ini` to the number of frames in the SHP on each animation with `Reverse=yes` that has `End` but no `LoopEnd`, so that it still starts with the same frame.
- Set `LoopEnd` in `art.ini` to the number of frames in the SHP on the `TurretAnim` of each building whose primary weapon has `Charges=yes`, if this animation has `End` but no `LoopEnd`. Otherwise the charge time changes.
- Replace `End=0` and `LoopEnd=0` in `art.ini` with `1` on animations that should end a pass after the first frame.
credit:
- ZivDero
---

**`End`:** without [`End`](/keys/end/), or with `0` or `-1`, an animation now always uses the number of frames in the SHP that it shows. Before, the number could come from `<AnimType ID>.SHP`, even if the animation used another file. `End=0` and `LoopEnd=0` really meant `0`, unless the animation had `DemandLoad=yes`, or `NewTheater=yes` without `Theater=yes`.

**`LoopEnd`:** without [`LoopEnd`](/keys/loopend/), or with `0` or `-1`, the value of `End` is now always used. Before, an animation without `LoopEnd` used the number of frames in the SHP, even if `End` was set, except with `DemandLoad=yes`. So `End` alone now also sets:

- where the loop of an animation ends
- the first frame of an animation with `Reverse=yes`
- the charge time of a building whose primary weapon has `Charges=yes`, if `End` is set on its `TurretAnim`

**Files:** [`Image`](/keys/image/#scope-animtype), [`Theater`](/keys/theater/#scope-animtype) and [`NewTheater`](/keys/newtheater/#scope-animtype) now determine the file of an animation in the same way on every map and after a saved game is loaded. These cases were different before:

- With neither `Theater=yes` nor `NewTheater=yes`, an animation was invisible after loading if `<Image>.SHP` was missing, even if `<AnimType ID>.SHP` existed.
- With `NewTheater=yes`, an animation was invisible after loading if the file for the theater was missing, even if it had used the file with the original name before.
- With `Theater=yes`, an animation without a file for the theater under its own name first looked for one with the name in `Image`, if the previous map had the same theater, and only then for `<AnimType ID>.SHP`.

The largest frame, at which `Crater`, `Scorch` and `Flamer` take effect, is now also taken from the SHP that is shown. Without a file, it is frame 0.

**Missing files:** an animation with `End=-1` no longer crashes the game if its SHP is missing. It is invisible, and its last pass ends after the first frame. An animation with `IsFlamingGuy=yes` and without a file no longer crashes the game when the infantry stops running. It is removed immediately.
