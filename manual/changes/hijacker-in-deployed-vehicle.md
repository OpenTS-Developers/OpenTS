---
title: Fix hijackers disappearing when a stolen vehicle deploys
category: fix
release: 0.3.0
targets:
- type: key
  id: VehicleThief
  effect: changed
- type: key
  id: BuildLimit
  effect: changed
- type: system
  id: capture
  effect: changed
credit:
- ZivDero
- Rampastring
---

When a stolen vehicle deployed, the [vehicle thief](/systems/capture/#vehicle-thieves) inside was lost. The player could then build another one despite its [`BuildLimit`](/keys/buildlimit/), and nobody got out when the vehicle was destroyed.

Now the thief stays inside while the vehicle deploys and undeploys. It counts toward the limit and gets out when the deployed vehicle is destroyed, except by a [demolition charge](/systems/capture/#demolition-charges).

The same now applies to a thief with [`Crushable=yes`](/keys/crushable/) that is run over by the vehicle that it is stealing.

Rampastring is credited for fixing the same problem in Vinifera.
