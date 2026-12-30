---
title: Fix units getting stuck on a service depot during an ion storm
category: fix
release: 0.3.0
targets:
- type: system
  id: repair
  effect: changed
credit: [JoyfulShush, ZivDero]
---

A vehicle whose repair ended during an ion storm stayed on the service depot, even after the storm, until it got another order. Now it leaves immediately, except for hover units, which can only move again [after the storm](/systems/ion-storms/#units).

An aircraft could take off from the service depot during the storm. Now it stays there until the storm ends.
