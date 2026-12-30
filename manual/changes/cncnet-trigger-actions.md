---
title: Add 13 trigger actions, such as Give Credits and Create Building At
category: feature
release: 0.2.0
targets:
- type: action
  id: TACTION_GIVE_CREDITS
  effect: added
- type: action
  id: TACTION_ENABLE_SHORT_GAME
  effect: added
- type: action
  id: TACTION_DISABLE_SHORT_GAME
  effect: added
- type: action
  id: TACTION_CREATE_BUILDING_AT
  effect: added
- type: action
  id: TACTION_HOUSE_DESTROY_ALL
  effect: added
- type: action
  id: TACTION_MAKE_ELITE
  effect: added
- type: action
  id: TACTION_ENABLE_ALLY_REVEAL
  effect: added
- type: action
  id: TACTION_DISABLE_ALLY_REVEAL
  effect: added
- type: action
  id: TACTION_CREATE_AUTOSAVE
  effect: added
- type: action
  id: TACTION_DELETE_OBJECT
  effect: added
- type: action
  id: TACTION_ALL_ASSIGN_MISSION
  effect: added
- type: action
  id: TACTION_MAKE_ALLY_ONE_WAY
  effect: added
- type: action
  id: TACTION_MAKE_ENEMY_ONE_WAY
  effect: added
credit: [ZivDero, Rampastring]
---

These trigger actions are new:

- **Money and buildings:** [Give Credits...](/mapping/actions/taction-give-credits/), [Create Building At...](/mapping/actions/taction-create-building-at/)
- **Units and buildings with the tag of the trigger:** [Make Elite](/mapping/actions/taction-make-elite/), [Delete Attached Objects](/mapping/actions/taction-delete-object/)
- **Houses:** [All Assign Mission...](/mapping/actions/taction-all-assign-mission/), [Destroy all of...](/mapping/actions/taction-house-destroy-all/)
- **Alliances:** [Make Ally (One-Way)...](/mapping/actions/taction-make-ally-one-way/), [Make Enemy (One-Way)...](/mapping/actions/taction-make-enemy-one-way/), [Enable Ally Reveal](/mapping/actions/taction-enable-ally-reveal/), [Disable Ally Reveal](/mapping/actions/taction-disable-ally-reveal/)
- **Rules of the match:** [Enable Short Game](/mapping/actions/taction-enable-short-game/), [Disable Short Game](/mapping/actions/taction-disable-short-game/)
- **Saving:** [Create Autosave](/mapping/actions/taction-create-autosave/)

Rampastring wrote the ts-patches version that these actions follow.
