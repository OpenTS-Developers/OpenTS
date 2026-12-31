---
title: Drop pods
summary: "How to land infantry in drop pods, and how the pods fly, look and fire."
category: superweapons-special
keys:
  - AtmosphereEntry
  - C4Warhead
  - DropPod
  - Droppod
  - DropPodAngle
  - DropPodHeight
  - DropPodInfantryMinimum
  - DropPodInfantryMaximum
  - DropPodSpeed
  - DropPodWeapon
related:
  - type: internal
    id: locomotion
---

Infantry can land in drop pods, in two ways:

- with a [superweapon](/systems/drop-pods/#drop-pod-superweapon), which lands a few `E1` and `E2` infantry units
- as [reinforcements](/systems/drop-pods/#teams-in-drop-pods) from a trigger, with a team of any infantry

Each infantry unit has its own pod. The flight, weapon and artwork are the same for all drop pods in the game.

## Drop pod superweapon

The superweapon lands infantry around its target. Each one is an `E1` or an `E2`, at random:

```ini title="rules.ini"
[General]
DropPodInfantryMinimum=3  ; integer, 0 or more
DropPodInfantryMaximum=5  ; integer, 0 or more

[SOMESUPERWEAPON]         ; SuperWeaponType
Type=                     ; set it to DropPod
Action=                   ; set it to DropPod for the mouse pointer
```

Set everything else as for any other [superweapon](/systems/superweapons/), such as the building that gives it to the player.

The number of pods is random, from the minimum to the maximum. For a fixed number, set both to the same value: if the minimum is higher than the maximum, the game swaps them.

The names `E1` and `E2` can't be changed. Both infantry types have to exist, or the game crashes. To land other infantry, use a [team](/systems/drop-pods/#teams-in-drop-pods).

The infantry is elite if [`VeteranCap`](/keys/veterancap/) is `2`. With the default `1`, it is veteran. It lands close together on free cells near the target, so the player can also target water or a building. After landing, it attacks enemies nearby. The AI lands it near its own base.

## Teams in drop pods

A trigger can bring a team of infantry in drop pods. The team needs these settings:

```ini title="map file"
[TaskForces]
0=DROPFORCE

[DROPFORCE]             ; example TaskForce
Name=Drop force
0=4,E1                  ; four E1, only infantry is possible

[TeamTypes]
0=DROPTEAM

[DROPTEAM]              ; example TeamType
Name=Drop team
Droppod=yes             ; boolean, lands in drop pods
House=GDI               ; owner of the infantry
TaskForce=DROPFORCE
Script=DROPSCRIPT       ; required, defined under [ScriptTypes]
Waypoint=A              ; A is waypoint 0, where the first one lands
VeteranLevel=2          ; 1 is regular, 2 is veteran, 3 is elite
```

The trigger needs the action [Reinforcement (team)](/mapping/actions/taction-reinforcements/), or [Reinforcement (team) at waypoint](/mapping/actions/taction-reinforcements-special/) to land the team at another waypoint.

The first infantry unit lands at the waypoint or near it. The others land in a line north of it, which is up and to the right on the screen, with one cell for each. Infantry that lands on a blocked cell [is lost](/systems/drop-pods/#landing), so choose a waypoint with enough free cells north of it. Keep away from bridges, because pods don't land on them.

When the infantry lands, it leaves the team and no longer follows the `Script`.

## Flight

A drop pod appears high above the ground, to one side of its landing place, and falls in a straight line:

```ini title="rules.ini"
[General]
DropPodHeight=1500      ; integer, leptons, above 0, where the fall begins
DropPodAngle=1.178      ; float, radians, 0.393 (flat) to 1.178 (steep)
DropPodSpeed=40         ; integer, leptons per frame, just before landing
```

The pod normally brakes while it falls. Its speed at the start is about a tenth of `DropPodHeight`, or `DropPodSpeed` if that is higher.

Enemies can shoot at a falling pod with [`AA=yes`](/keys/aa/) weapons. The pod has no health of its own: the infantry inside takes the damage, and if it dies, the pod is destroyed.

Pods nearly always come from the right side of the screen. Near the edges of the playable area, they can come from another side.

## Weapon

Falling drop pods can fire at their landing place:

```ini title="rules.ini"
[General]
DropPodWeapon=          ; WeaponType, also adds a smoke trail

[SOMEWEAPON]            ; WeaponType, list it in [Weapons]
Damage=0                ; integer, 0 or more, each shot does twice as much
Warhead=                ; WarheadType, required
Report=                 ; list of VocTypes, set at least one
```

The pod fires every 3 frames until it lands, unless a unit or building of its owner or an ally is on the landing cell. So a longer [fall](/systems/drop-pods/#flight) usually means more shots. You can make it longer with a higher `DropPodHeight`, a lower `DropPodSpeed` or a lower `DropPodAngle`.

The other settings of the weapon, such as `ROF`, `Range` and `Projectile`, have no effect.

The shots also damage the owner's and allied units near the landing place, including infantry that has already landed. To prevent this, set [`AffectsAllies=no`](/keys/affectsallies/) on the warhead.

## Artwork

Two animations belong to each drop pod, one in the air and one on the ground:

```ini title="rules.ini"
[AudioVisual]
AtmosphereEntry=        ; AnimType, where the fall begins
DropPod=                ; list of AnimTypes, where the pod lands
```

The falling pod is always drawn with `POD.SHP`, regardless of the infantry in it. The file needs two frames: the first for pods that come from the right, the second for pods from the left. It uses the unit palette with the color of the owner, and needs no shadow frames.

`DPOD.VXL` and `DPOD.HVA` from the original game aren't used.

## Landing

The landing place is chosen when the pod appears. If the cell is blocked when the pod lands, such as by water, a building, enemy infantry or any vehicle, the pod explodes and its infantry is lost. The explosion deals 100 points of damage, uses the [`C4Warhead`](/keys/c4warhead/), and also damages units and buildings there.

Pods can also land a cell away from the chosen place.
