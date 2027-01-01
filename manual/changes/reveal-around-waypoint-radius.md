---
title: Allow Reveal around waypoint to set its own radius
category: feature
release: 0.3.0
targets:
- type: action
  id: TACTION_REVEAL_SOME
  effect: changed
credit:
- JoyfulShush
---

The trigger action [Reveal around waypoint](/mapping/actions/taction-reveal-some/) now has a field for the radius, and one to reveal high ground that units couldn't see from the waypoint. With a radius of `0` or less, it still uses [`RevealTriggerRadius`](/keys/revealtriggerradius/).
