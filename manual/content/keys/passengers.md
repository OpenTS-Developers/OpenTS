---
key: Passengers
summary: How much room a vehicle or aircraft has for passengers.
section: transports#setting-up-a-transport
see_also: [Size, SizeLimit, IsVehicleTransport, PipScale, MaxPips, CrewEscape, Crewed, VisibleLoad, AIIonCannonAPCValue]
when_omitted:
  kind: value
  value: "0"
---

It only works on vehicles and aircraft, so units can't use it to enter buildings.

With a value above `0`, deploying a vehicle only unloads its passengers, even if nobody is aboard. So don't set `Passengers` on these vehicles:

- With [`DeploysInto`](/keys/deploysinto/), the player can't deploy the vehicle into its building.
- With [`IsMobileEMP=yes`](/keys/ismobileemp/), it can't fire its EMP.
- With [`Harvester=yes`](/keys/harvester/#scope-unittype) or [`Weeder=yes`](/keys/weeder/#scope-unittype), it never unloads at a building.

Don't set [`DeathFrames`](/keys/deathframes/) on a vehicle with `Passengers`, or everyone aboard is lost when it is destroyed.
