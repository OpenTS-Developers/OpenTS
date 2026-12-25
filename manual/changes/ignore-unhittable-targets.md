---
title: Ignore targets no weapon can hit
category: fix
release: 0.3.0
targets:
- type: system
  id: target-selection
  effect: changed
- type: system
  id: ai-team-execution
  effect: changed
- type: key
  id: AA
  effect: changed
- type: key
  id: AG
  effect: changed
credit:
- ZivDero
---

An armed object showed the attack cursor over targets none of its weapons could hit and kept them as targets, so a Titan could be ordered to attack an aircraft in flight that it could never shoot. Such a target now gets no attack cursor, even with the force-fire key, is never picked by a scan, does not make the object return fire, and is dropped when it is assigned or when its kind changes, such as an aircraft taking off. Pointing a structure at an aircraft in flight no longer shows the attack cursor unless one of its weapons is `AA=yes`. A medic or repair vehicle gets no healing or repair cursor over an object its weapon cannot hit, and an aircraft on guard no longer picks a target it cannot hit. Infantry and vehicles go around such a target when it blocks their way instead of stopping to attack it. Infantry that captures or sabotages buildings, and hunter seekers, keep the targets they use without firing.

A team member that cannot hit the team's target is no longer sent after it. It follows the team and fights what it can hit. When an armed member cannot hit the target and no member can hit or otherwise use it, the team returns to the target its Script gave, or moves on to the next line of its Script if it was already on that target.

A landed aircraft now counts for every check as a land target, or as a surface target when it stands on water or a beach, so an object whose weapon may hit that kind returns its fire.
