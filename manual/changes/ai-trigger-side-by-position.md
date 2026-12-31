---
title: AI triggers can be limited to any side, by its position in [Sides]
category: fix
release: 0.2.0
targets:
- type: format
  id: ai_triggers
  effect: changed
credit: [ZivDero]
---

The Side field of an [AI trigger](/mapping/ai-triggers/) is now the position of a side in `[Sides]` of `rules.ini`, counted from `1`. The AI trigger is then only for houses that act like a country of this side. `0` is for everyone, as before. If the number is higher than the number of sides, nobody uses the AI trigger.

Before, `1` was for houses that act like the first country in `[Houses]`, `2` for those that act like the second, and all other numbers were for everyone. With the original rules, `1` and `2` have the same effect as before. If your `ai.ini` or map has other numbers, check them.

In files for ts-patches and Vinifera, the field is the position of a country in `[Houses]`. They work without changes if each country has the same position there as its side has in `[Sides]`. Otherwise, [replace each number](/using/porting-vinifera-mods/#aiini) with the position of the side of this country.
