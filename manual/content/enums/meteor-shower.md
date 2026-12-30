---
enum_id: MeteorShowerType
slug: meteor-shower
title: Meteor shower intensity
summary: "How many meteors a trigger drops around a waypoint, and in how large an area."
representation: integer
bindings:
  key_value_types: []
  scripting_parameter_types: [meteor-shower]
source_files: [code/meteor.hh, code/taction.cpp]
values:
  - { constant: SHOWER_DRIZZLE, value: 0, input: "0", meaning: "1 to 3 meteors, up to about 1 cell from the waypoint." }
  - { constant: SHOWER_SHOWER, value: 1, input: "1", meaning: "5 to 7 meteors, up to about 2 cells from the waypoint." }
  - { constant: SHOWER_DOWNPOUR, value: 2, input: "2", meaning: "9 to 11 meteors, up to about 3 cells from the waypoint." }
  - { constant: SHOWER_ARMAGEDDON, value: 3, input: "3", meaning: "15 to 17 meteors, up to about 5 cells from the waypoint." }
---

They land at random places in a square around the waypoint, and the more meteors there are, the larger the square is.

The intensity doesn't change how strong the meteors are. Each one is the animation `METLARGE` or `METSMALL`, chosen at random, and their [`Damage`](/keys/damage/#scope-animtype) and [`Warhead`](/keys/warhead/#scope-animtype) in `art.ini` determine the damage.

Only use `0` to `3` in the action [Meteor Shower At...](/mapping/actions/taction-meteor-shower/). With other numbers, the game can crash.
