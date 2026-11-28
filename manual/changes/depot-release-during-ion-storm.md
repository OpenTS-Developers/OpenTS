---
title: Service depots release repaired objects correctly during ion storms
category: fix
release: 0.3.0
targets:
- type: system
  id: repair
  effect: changed
credit: [JoyfulShush, ZivDero]
---

A vehicle that finished repairing at a service depot during an ion storm used to stay on the pad without power, even after the storm ended, until it got another order. It now leaves the depot at once.

An aircraft released during a storm could get its power back and take off. It now stays grounded on the pad until the storm ends.
