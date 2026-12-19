---
key: Ammo
summary: How many rounds an object carries or how many visitors a hospital or armory can admit.
see_also: ["system:repair"]
when_omitted:
  kind: value
  value: "-1"
---

An object starts with the specified number of rounds. A negative value gives it unlimited ammunition. With `Ammo=0`, it cannot fire.

Most weapons spend one round per shot. Aircraft spend one round per [salvo](/keys/salvo/) and can finish their last salvo after the ammunition count reaches zero.

How an empty pool refills depends on the object:

- A structure refills its whole pool as soon as it empties. Hospitals and armories are the exception described below.
- A docked aircraft regains one round at a time at a [rearming building](/keys/unitreload/). See [reload intervals and target orders](/systems/repair/#unitreload-is-a-different-service).
- A [`ManualReload=yes`](/keys/manualreload/) vehicle can refill its whole pool for free at a service depot.
- A [`NoMovingFire=yes`](/keys/nomovingfire/) vehicle regains one shot at a time while it stands still.
- An infantryman refills its whole pool when its fear wears off. A [`FraidyCat=yes`](/keys/fraidycat/) infantryman panics as it fires its last shot, so it recovers once it calms down. Other infantry stay empty until damage frightens them and they calm down again. A [`Fearless=yes`](/keys/fearless/) or [`Doggie=yes`](/keys/doggie/) infantryman never refills.

For a [hospital](/keys/hospital/) or [armory](/keys/armory/), `Ammo` limits the number of [visits](/systems/repair/#hospitals-and-armories) per building. Each admission uses one visit. The building never regains spent visits. `Ammo=0` prevents entry. An omitted or negative value allows unlimited visits.
