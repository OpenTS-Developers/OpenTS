---
title: Charging defenses that don't use power now fire during low power
category: balance
release: 0.2.0
targets:
- type: key
  id: Charges
  effect: changed
- type: system
  id: power
  effect: changed
credit: [ZivDero, dkeeton]
---

Buildings whose primary weapon has [`Charges=yes`](/keys/charges/) couldn't charge during low power. Now only [`Powered=yes`](/keys/powered/) stops them, if they also use power. With the original rules, this means that CABAL's obelisks `AAOB` and `CROB` can now fire during low power, but the Obelisk of Light still can't.

A building with `Powered=yes` and [`TogglePower=no`](/keys/togglepower/) can't fire during low power either if it uses power, but it no longer loses a finished charge as long as it has a target. It can fire as soon as there is enough power again.

dkeeton is credited for the ts-patches change this follows.
