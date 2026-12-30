---
key: Totable
summary: Whether carryalls can pick up this vehicle.
section: transports#carryalls
see_also: ["Carryall", "Passengers"]
when_omitted:
  kind: value
  value: "yes"
---

Carryalls ignore the [`Size`](/keys/size/#scope-aircrafttype) of a vehicle, so `Totable=no` is the only way to exclude one that is too large.

With `no`, the vehicle can still enter a transport with [`IsVehicleTransport=yes`](/keys/isvehicletransport/).
