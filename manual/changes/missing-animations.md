---
title: Fix crashes when an animation is missing
category: fix
release: 0.3.0
targets:
- type: key
  id: AnimList
  effect: changed
- type: key
  id: AtmosphereEntry
  effect: changed
- type: key
  id: BarrelExplode
  effect: changed
- type: key
  id: BombParachute
  effect: changed
- type: key
  id: BridgeExplosions
  effect: changed
- type: key
  id: C4Warhead
  effect: changed
- type: key
  id: Charges
  effect: changed
- type: key
  id: DeadBodies
  effect: changed
- type: key
  id: Dig
  effect: changed
- type: key
  id: DropPod
  effect: changed
- type: key
  id: DropPodWeapon
  effect: changed
- type: key
  id: DropZoneAnim
  effect: changed
- type: key
  id: EMPulseSparkles
  effect: changed
- type: key
  id: FirestormActiveAnim
  effect: changed
- type: key
  id: FirestormAirAnim
  effect: changed
- type: key
  id: FirestormGroundAnim
  effect: changed
- type: key
  id: FirestormIdleAnim
  effect: changed
- type: key
  id: FlamingInfantry
  effect: changed
- type: key
  id: InfantryExplode
  effect: changed
- type: key
  id: IonBeam
  effect: changed
- type: key
  id: IonBlast
  effect: changed
- type: key
  id: IonLightningDamage
  effect: changed
- type: key
  id: IonStormWarhead
  effect: changed
- type: key
  id: LargeFire
  effect: changed
- type: key
  id: MetallicDebris
  effect: changed
- type: key
  id: OnFire
  effect: changed
- type: key
  id: Parachute
  effect: changed
- type: key
  id: SiloDamage
  effect: changed
- type: key
  id: SmallFire
  effect: changed
- type: key
  id: SplashList
  effect: changed
- type: key
  id: TreeFire
  effect: changed
- type: key
  id: TurretAnim
  effect: changed
- type: key
  id: VeinAttack
  effect: changed
- type: key
  id: Wake
  effect: changed
credit:
- ZivDero
- CCHyper
---

The game crashed when it needed an animation that the mod had left out, such as [`Wake`](/keys/wake/), [`Parachute`](/keys/parachute/), `FIRE3` or the [`AnimList`](/keys/animlist/) of a warhead. Now there is just no animation.

[`OnFire`](/keys/onfire/) and [`TreeFire`](/keys/treefire/) can also have fewer animations than before.

CCHyper is credited for the Vinifera fix that this follows.
