---
key: RadarInvisible
scope: aircrafttype
label: Units, buildings and other objects
summary: Does nothing. To hide a unit from the radar of other players, use the ability RADAR_INVISIBLE.
no_effect: true
when_omitted:
  kind: context-dependent
  note: An AnimType, BulletType, OverlayType, SmudgeType, TerrainType or VoxelAnimType section starts at yes. Every other object type starts at no.
---

Units only get this [ability](/systems/veterancy/#abilities) with a promotion. [`Invisible=yes`](/keys/invisible/) hides a unit or building from everyone's radar, but also from other players on the map.
