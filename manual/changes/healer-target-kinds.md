---
title: Allow infantry to repair vehicles, and healers to heal both infantry and vehicles
category: feature
release: 0.2.0
targets:
- type: key
  id: Mechanic
  effect: added
- type: key
  id: OmniHealer
  effect: added
- type: format
  id: save-games
  effect: changed
credit: [ZivDero, CCHyper, Rampastring]
---

Infantry with [`Mechanic=yes`](/keys/mechanic/) and a [healing weapon](/systems/repair/#healing-weapons) heals vehicles instead of infantry. With [`OmniHealer=yes`](/keys/omnihealer/), infantry and vehicles with a healing weapon heal both. This applies to the targets that they choose automatically and to the ones that a player can click.

Vehicles with a healing weapon now also finish repairing a deployed vehicle, or an aircraft that has landed next to buildings, not on a landing pad. They used to abandon it as soon as they couldn't fire at it.
