---
title: MultipleFactory now multiplies the build time for each extra factory
category: balance
release: 0.2.0
breaking: true
migration:
- 'If `MultipleFactory` in `[General]` of `rules.ini` is missing or above `0`, set it to the build time multiplier that you want for each extra factory. With `0.8`, each one shortens the build time by about 20%, and `0` turns the bonus off.'
targets:
- type: key
  id: MultipleFactory
  effect: changed
- type: key
  id: MultipleFactoryCap
  effect: added
- type: system
  id: production
  effect: changed
credit: [ZivDero, CCHyper, dkeeton, Krnyoshi]
---

As in Red Alert 2, every factory of the same kind after the first one now multiplies the build time by [`MultipleFactory`](/keys/multiplefactory/). With `0.8`, it is about 80% with two factories and 64% with three.

Before, the build time was divided once by `(factories - 1) × MultipleFactory`. With `1`, a second factory had no effect and a third one halved the build time. Below `1`, a second factory made it longer. The original rules have `MultipleFactory=0`, which still gives no bonus.

The new setting [`MultipleFactoryCap`](/keys/multiplefactorycap/) limits how many factories count.

CCHyper is credited for the Vinifera version this follows, dkeeton for the ts-patches port of the Red Alert 2 formula, and Krnyoshi for the fix to Vinifera's cap.
