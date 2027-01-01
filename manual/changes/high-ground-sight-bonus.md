---
title: Fix a wrong sight range for units and buildings on very high ground
category: fix
release: 0.3.0
targets:
- type: system
  id: map-visibility
  effect: changed
- type: key
  id: LeptonsPerSightIncrease
  effect: changed
credit:
- ZivDero
---

Infantry, vehicles and buildings that were high enough for a [sight bonus](/keys/leptonspersightincrease/) of 130% or more got a smaller bonus, saw less far than their `Sight`, or saw nothing. With the default `LeptonsPerSightIncrease=50`, this began at a height of 650 leptons. Units on height level 7 are that high, and so are jumpjets with the default [`CruiseHeight`](/keys/cruiseheight/) over level 3. Now the bonus goes on increasing with the [height](/systems/map-visibility/#height).
