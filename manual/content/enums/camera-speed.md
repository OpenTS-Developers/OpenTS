---
enum_id: ScrollSpeedType
slug: camera-speed
title: Camera speed
summary: "How long the view takes to move to a waypoint or a team."
representation: integer
bindings:
  key_value_types: []
  scripting_parameter_types: [camera-speed]
source_files: [code/scrspeed.hh, code/tactical.cpp]
values:
  - { constant: SCROLL_SPEED_0, value: 0, input: "0", meaning: "Slowest, about 667 frames." }
  - { constant: SCROLL_SPEED_1, value: 1, input: "1", meaning: "About 334 frames." }
  - { constant: SCROLL_SPEED_2, value: 2, input: "2", meaning: "About 134 frames." }
  - { constant: SCROLL_SPEED_3, value: 3, input: "3", meaning: "About 34 frames." }
  - { constant: SCROLL_SPEED_4, value: 4, input: "4", meaning: "Fastest, about 17 frames." }
---

The time is the same for every distance, so the view moves faster if it has further to go. For long distances, choose a lower number, which takes longer, if the player should see what is on the way.

These speeds are for the trigger action [Center Camera at Waypoint...](/mapping/actions/taction-center-viewpoint/) and the team mission [Center view on team](/mapping/missions/tmission-center-viewpoint/). With a negative number, such as `-1`, the view jumps there immediately. With a number above `4`, it doesn't move.
