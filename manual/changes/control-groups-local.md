---
title: Fix control groups interfering with triggers and teams
category: fix
release: 0.3.0
targets:
- type: key
  id: Group
  scope: teamtype
  effect: changed
- type: action
  id: TACTION_WAKEUP_GROUP
  effect: changed
- type: action
  id: TACTION_SET_GROUP_ID
  effect: changed
credit:
- ZivDero
---

When a player assigned a [control group](/systems/band-selection/#control-groups), its units also got this number as the [group](/systems/ai-team-production/#groups) that teams and triggers use, but only on this player's computer. A team of the player's house with the group `-1` then didn't recruit them, and [Wakeup group](/mapping/actions/taction-wakeup-group/) woke up the control group with its number. In multiplayer, a team or trigger that depended on this could put the match out of sync.

Now the two are separate. Teams can recruit units from a control group, and these units stay in the control group. The group from the map file, from [Set Group ID](/mapping/actions/taction-set-group-id/) or from a team no longer puts a unit into the control group with the same number.
