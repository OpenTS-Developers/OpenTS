---
enum_id: CategoryType
slug: object-category
title: Object category
summary: "Classes of units and buildings, such as Civilian or Transport, for the dropship loadout."
representation: token
bindings:
  key_value_types: [CategoryType]
  scripting_parameter_types: []
source_files: [code/category.hh, code/category.cpp]
values:
  - { constant: CATEGORY_SOLDIER, value: 0, input: "Soldier", meaning: "Combat infantry." }
  - { constant: CATEGORY_CIVILIAN, value: 1, input: "Civilian", meaning: "Civilian. Not offered in the dropship loadout by default." }
  - { constant: CATEGORY_VIP, value: 2, input: "VIP", meaning: "Special infantry, such as an agent or a commando." }
  - { constant: CATEGORY_RECON, value: 3, input: "Recon", meaning: "Reconnaissance vehicle." }
  - { constant: CATEGORY_AFV, value: 4, input: "AFV", meaning: "Armored fighting vehicle." }
  - { constant: CATEGORY_IFV, value: 5, input: "IFV", meaning: "Infantry fighting vehicle." }
  - { constant: CATEGORY_ARTY, value: 6, input: "LRFS", meaning: "Artillery and other vehicles with a long range." }
  - { constant: CATEGORY_SUPPORT, value: 7, input: "Support", meaning: "Other support vehicle." }
  - { constant: CATEGORY_TRANSPORT, value: 8, input: "Transport", meaning: "Ground transport vehicle." }
  - { constant: CATEGORY_AIRSUPPORT, value: 9, input: "AirPower", meaning: "Combat aircraft." }
  - { constant: CATEGORY_AIRTRANSPORT, value: 10, input: "AirLift", meaning: "Transport aircraft." }
---

Only `Civilian` has an effect, and only for infantry: the player can't choose civilians for the [dropships](/systems/mission-settings/#dropship-loadout) if the mission doesn't have a list of [`AllowableUnits`](/keys/allowableunits/).

You can also enter a longer name:

| Value | Longer name |
| --- | --- |
| `VIP` | `VIP/Agent` |
| `Recon` | `Recon Vehicle` |
| `AFV` | `Armored Fighting Vehicle` |
| `IFV` | `Infantry Fighting Vehicle` |
| `LRFS` | `Indirect Fire Support` |
| `Support` | `Misc. Support Vehicle` |
| `Transport` | `Transport Vehicle` |
| `AirPower` | `Air Combat Support` |
| `AirLift` | `Air Transport` |
