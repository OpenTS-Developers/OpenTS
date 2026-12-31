---
title: Allow buildings to pay credits regularly or when they are captured
category: feature
release: 0.2.0
targets:
- type: key
  id: ProduceCashStartup
  effect: added
- type: key
  id: ProduceCashStartupOneTime
  effect: added
- type: key
  id: ProduceCashAmount
  effect: added
- type: key
  id: ProduceCashDelay
  effect: added
- type: key
  id: ProduceCashBudget
  effect: added
- type: key
  id: ProduceCashResetOnCapture
  effect: added
- type: system
  id: produce-cash
  effect: added
- type: format
  id: save-games
  effect: changed
credit: [ZivDero, CCHyper, Rampastring]
---

A building with [`ProduceCashAmount`](/keys/producecashamount/) gives its owner this many credits every [`ProduceCashDelay`](/keys/producecashdelay/) frames, or takes them if the number is negative. [`ProduceCashBudget`](/keys/producecashbudget/) limits the total for each building, and [`ProduceCashResetOnCapture=yes`](/keys/producecashresetoncapture/) gives each new owner the full budget again. There are no payments while the owner's country has `MultiplayPassive=yes`.

[`ProduceCashStartup`](/keys/producecashstartup/) is a bonus for capturing the building from an owner whose country has `MultiplayPassive=yes`. With [`ProduceCashStartupOneTime=yes`](/keys/producecashstartuponetime/), only the first of these captures pays it.

A building with `Powered=yes` stops its regular payments while it is switched off, disabled by an EMP or on [low power](/systems/produce-cash/#low-power). Afterward, the delay continues where it stopped.
