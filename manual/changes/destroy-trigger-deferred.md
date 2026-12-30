---
title: Fix memory errors when a map removes several triggers or tags at once
category: fix
release: 0.1.0
targets:
- type: action
  id: TACTION_DESTROY_TRIGGER
  effect: changed
- type: action
  id: TACTION_DESTROY_TAG
  effect: changed
credit: [ZivDero, tomsons26]
---

[Destroy Trigger](/mapping/actions/taction-destroy-trigger/) and [Destroy Tag](/mapping/actions/taction-destroy-tag/) now remove triggers and tags at the end of the frame. Before, they did it immediately. If several were removed at once, the game could read past the end of its list, and a trigger or tag that removed itself was deleted while its action was still being executed.

As before, a trigger can't fire anymore once an action has removed it.
