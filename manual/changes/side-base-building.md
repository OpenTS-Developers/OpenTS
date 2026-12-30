---
title: Allow each side to have its own power plants, base defenses, walls and hunter-seeker
category: feature
release: 0.2.0
targets:
- type: key
  id: RegularPowerPlant
  effect: added
- type: key
  id: AdvancedPowerPlant
  effect: added
- type: key
  id: PowerTurbine
  effect: added
- type: key
  id: HunterSeeker
  scope: side
  effect: added
- type: key
  id: AIWallTowers
  effect: added
- type: key
  id: AIBaseDefenseCoefficient
  effect: added
- type: key
  id: AIWallDefense
  effect: added
- type: key
  id: AIWallDefenseCoefficient
  effect: added
- type: key
  id: AIBuildsWalls
  scope: side
  effect: added
- type: key
  id: AIBaseDefensePlaceholders
  effect: added
- type: key
  id: AIBaseDefensesWithWalls
  effect: added
- type: key
  id: GDIHunterSeeker
  effect: changed
- type: key
  id: NodHunterSeeker
  effect: changed
- type: key
  id: GDIPowerPlant
  effect: changed
- type: key
  id: GDIPowerTurbine
  effect: changed
- type: key
  id: NodRegularPower
  effect: changed
- type: key
  id: NodAdvancedPower
  effect: changed
- type: key
  id: WallTower
  effect: changed
- type: key
  id: GDIBaseDefenseCoefficient
  effect: changed
- type: key
  id: NodBaseDefenseCoefficient
  effect: changed
- type: key
  id: GDIWallDefense
  effect: changed
- type: key
  id: GDIWallDefenseCoefficient
  effect: changed
- type: key
  id: NodAIBuildsWalls
  effect: changed
- type: system
  id: ai-base-building
  effect: changed
- type: system
  id: superweapons
  effect: changed
credit: [ZivDero, CCHyper, tomsons26]
---

The AI now builds its [base](/systems/ai-base-building/) with the settings of its side, or in a mission with the settings of the side that its house [acts as](/keys/actslike/). They are read from the section of the side in `rules.ini`:

- [`RegularPowerPlant`](/keys/regularpowerplant/), [`AdvancedPowerPlant`](/keys/advancedpowerplant/) and [`PowerTurbine`](/keys/powerturbine/) for [more power](/systems/ai-base-building/#power-plants)
- [`AIBaseDefenseCoefficient`](/keys/aibasedefensecoefficient/), [`AIBaseDefensePlaceholders`](/keys/aibasedefenseplaceholders/) and [`AIBaseDefensesWithWalls`](/keys/aibasedefenseswithwalls/) for the number of [base defenses](/systems/ai-base-building/#base-defenses)
- [`AIBuildsWalls`](/keys/aibuildswalls/#scope-side) for [walls](/systems/ai-base-building/#walls)
- [`AIWallTowers`](/keys/aiwalltowers/), [`AIWallDefense`](/keys/aiwalldefense/) and [`AIWallDefenseCoefficient`](/keys/aiwalldefensecoefficient/) for [wall towers](/systems/ai-base-building/#wall-towers)

[`HunterSeeker`](/keys/hunterseeker/#scope-side) in the same section sets the side's hunter-seeker.

Before, the AI of any side other than GDI and Nod used GDI's number of base defenses and Nod's power plants, and built no wall towers. If a side has no `RegularPowerPlant`, its AI now builds the first building in [`BuildPower`](/keys/buildpower/) that its country can own instead.

The older settings with `GDI` and `Nod` in their names, in `[General]` and `[AI]`, still work for the first two sides in `[Sides]`. With the original rules, the AI builds the same bases as before.

CCHyper and tomsons26 are credited for the side sections in Vinifera, which have the same settings for power plants, turbines and hunter-seekers.
