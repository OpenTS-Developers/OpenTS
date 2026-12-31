---
title: Building turrets
summary: "How to give a building a turret, as an animation or a voxel model, and a barrel that moves up and down."
category: buildings-economy
keys:
  - TurretAnim
  - TurretAnimDamaged
  - TurretAnimX
  - TurretAnimY
  - TurretAnimZAdjust
  - TurretAnimYSort
  - TurretAnimIsVoxel
  - TurretNotExportedOnGround
  - BarrelAnimIsVoxel
  - VoxelBarrelFile
  - VoxelBarrelScale
  - VoxelBarrelOffsetToBuildingPivotPoint
  - VoxelBarrelOffsetToRotatePivotPoint
  - VoxelBarrelOffsetToPitchPivotPoint
  - VoxelBarrelOffsetToBarrelEnd
related:
  - type: system
    id: building-animations
  - type: system
    id: weapons
  - type: system
    id: base-adjacency
  - type: format
    id: vxl-hva
---

A building can have one of three kinds of turret:

- An [animated turret](/systems/building-turrets/#animated-turrets) is an SHP that shows the turret and its barrel. It turns, but the barrel doesn't move up and down.
- An animated turret with a [voxel barrel](/systems/building-turrets/#voxel-barrels) is an SHP without the barrel. The barrel is a voxel model that also moves up and down.
- A [voxel turret](/systems/building-turrets/#voxel-turrets) is a voxel model, usually with a second one for the barrel, which also moves up and down.

The [turning speed](/systems/weapons/#turrets) is set with `ROT`, as for vehicles.

## Animated turrets

This kind of turret is an animation with 32 frames, one for each direction:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
Turret=no               ; boolean, yes: has a turret
TurretAnim=             ; AnimType, listed in [Animations], up to 15 characters
TurretAnimDamaged=      ; AnimType, same, default is TurretAnim
TurretAnimX=0           ; integer, pixels, to the right
TurretAnimY=0           ; integer, pixels, down
TurretAnimZAdjust=0     ; integer, -128 to 127, negative is closer
TurretAnimYSort=0       ; integer, leptons, -128 to 127, needs Surface=yes
```

In the first frame, the turret points to the top of the screen. The others follow counterclockwise, while the turret frames of an SHP vehicle go clockwise. An animation doesn't need frames for the shadow.

`TurretAnimX` and `TurretAnimY` are the distance from the center of the main image. Without a [voxel barrel](/systems/building-turrets/#voxel-barrels), they don't change where the shots start, so also set the [firing position](/systems/weapons/#firing-position).

The turrets of the [wall tower](/systems/base-adjacency/#wall-tower-upgrades) and of buildings that [show their charge](/systems/weapons/#charging-animation) work differently.

## Voxel turrets

The turret can also be a voxel model, with a barrel that moves up and down:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType
Turret=no               ; boolean, yes: has a turret
TurretAnimIsVoxel=no    ; boolean, yes: the turret is a voxel model
TurretAnim=             ; filename, without extension, up to 15 characters
```

```ini title="art.ini"
[SOMEIMAGE]             ; the Image of the building
NewTheater=no           ; boolean, has to be yes, and no Theater=yes
PrimaryFireFLH=0,0,0    ; X,Y,Z, leptons, also places the barrel
TurretNotExportedOnGround=no ; boolean, yes: barrel is in place in its model
```

The name determines which models are used:

| `TurretAnim` | Turret | Barrel |
| --- | --- | --- |
| Contains `TUR` after the 4th character, such as `ART2TUR` | `ART2TUR.VXL` | `ART2BARL.VXL`, optional |
| Any other name, such as `LASER` | `LASER.VXL`, turned and raised as a whole | None |

Every `.VXL` needs an `.HVA` file with the same name, or the game crashes.

Move the turret with [`TurretAnimX`](/keys/turretanimx/), [`TurretAnimY`](/keys/turretanimy/) and [`TurretAnimZAdjust`](/keys/turretanimzadjust/). The first two also move the point where the shots start. `TurretAnimDamaged` and `TurretAnimYSort` have no effect.

## Voxel barrels

An [animated turret](/systems/building-turrets/#animated-turrets) can have a voxel model as its barrel, so that the barrel moves up and down:

```ini title="rules.ini"
[SOMEBUILDING]          ; BuildingType with a TurretAnim
BarrelAnimIsVoxel=no    ; boolean, yes: the barrel is a voxel model
VoxelBarrelFile=        ; filename, without extension, up to 15 characters
VoxelBarrelScale=1      ; float, size of the model
VoxelBarrelOffsetToBuildingPivotPoint=0,0,0 ; X,Y,Z, model units
VoxelBarrelOffsetToRotatePivotPoint=0,0,0 ; X,Y,Z, model units
VoxelBarrelOffsetToPitchPivotPoint=0,0,0 ; X,Y,Z, model units
VoxelBarrelOffsetToBarrelEnd=0,0,0 ; X,Y,Z, leptons, where shots start
```

The `.VXL` needs an `.HVA` file with the same name. If one of them is missing, the game crashes.

The offsets are added to each other in this order, beginning at the position of the turret (`TurretAnimX` and `TurretAnimY`). Model units are the distances in the voxel model.

| Offset | What it moves |
| --- | --- |
| `…ToBuildingPivotPoint` | The barrel and the point around which it turns. This offset doesn't turn with the turret: `X` is to the lower right of the screen, `Y` to the upper right, `Z` up |
| `…ToRotatePivotPoint` | The barrel and the point around which it is raised. It turns with the turret: `X` is forward, `Y` to the left, `Z` up |
| `…ToPitchPivotPoint` | The model, away from the point around which it is raised. It turns and is raised with the barrel |
| `…ToBarrelEnd` | Only the point where shots start. It turns and is raised with the barrel |

The first three also move the point where shots start. They count as leptons there, so this point moves less than the barrel. Correct the difference with `VoxelBarrelOffsetToBarrelEnd`. It replaces [`PrimaryFireFLH`](/keys/primaryfireflh/) and [`SecondaryFireFLH`](/keys/secondaryfireflh/).
