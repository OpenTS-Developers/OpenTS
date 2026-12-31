---
title: Enable Trigger no longer restarts the timers of an enabled trigger
category: fix
release: 0.2.0
breaking: true
migration:
- 'Put [Disable Trigger](/mapping/actions/taction-disable-trigger/) before Enable Trigger in the `[Actions]` section of your map if you want to restart the timers of a trigger that is already enabled.'
targets:
- type: action
  id: TACTION_ENABLE_TRIGGER
  effect: changed
credit: [ZivDero, Rampastring]
---

If a trigger was already enabled, [Enable Trigger](/mapping/actions/taction-enable-trigger/) restarted the timers for its [Elapsed Time...](/mapping/events/tevent-time/) and [Random delay...](/mapping/events/tevent-random-time/) events. Now the action only works on disabled triggers, so timers that are already running keep counting.

Rampastring is credited for the Vinifera fix that this follows.
