---
title: Fix transports playing the deploy sound when they unload
category: fix
release: 0.3.0
targets:
- type: key
  id: DeploySound
  scope: global-rules
  effect: changed
credit:
- ZivDero
---

The [Deploy Object](/commands/deployobject/) hotkey played the global [`DeploySound`](/keys/deploysound/#scope-global-rules) even if all selected units were transports that unloaded. Now it doesn't play then.
