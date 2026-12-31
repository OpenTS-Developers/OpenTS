---
enum_id: RadarEventType
slug: radar-event
title: Radar event
summary: The six types of radar events, which show the player a place on the radar map.
representation: integer
bindings:
  key_value_types: []
  scripting_parameter_types: [radar-event]
source_files: [code/revent.hh]
values:
  - { constant: RADAREVENT_COMBAT, value: 0, input: "0", meaning: "Combat. Only from a trigger. Orange and dark red." }
  - { constant: RADAREVENT_NONCOMBAT, value: 1, input: "1", meaning: "Non-combat. Only from a trigger. Green." }
  - { constant: RADAREVENT_DROPZONE, value: 2, input: "2", meaning: "Drop zone. Only from a trigger. Green." }
  - { constant: RADAREVENT_BASE_ATTACKED, value: 3, input: "3", meaning: "Base attacked. A building of the player is attacked. Orange and dark red." }
  - { constant: RADAREVENT_HARVESTER_ATTACKED, value: 4, input: "4", meaning: "Harvester attacked. Somebody damages a harvester of the player, but doesn't destroy it. Orange and dark red." }
  - { constant: RADAREVENT_ENEMY_SENSED, value: 5, input: "5", meaning: "Enemy sensed. The player's sensors detect a cloaked or underground enemy. Yellow." }
---

Enter the number in the trigger action [Create Radar Event](/mapping/actions/taction-radar-event/), which can create all six types. The game only creates `3`, `4` and `5` by itself.

[`RadarEventDurations`](/keys/radareventdurations/), [`RadarEventVisibilityDurations`](/keys/radareventvisibilitydurations/) and [`RadarEventSuppressionDistances`](/keys/radareventsuppressiondistances/) need one value for each type, in the order of this table. [Radar events](/systems/radar/#radar-events) explains them.
