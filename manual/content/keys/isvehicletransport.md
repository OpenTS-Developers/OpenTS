---
key: IsVehicleTransport
summary: Lets vehicles enter this transport, not just infantry.
section: transports#setting-up-a-transport
see_also: [Passengers, Size, SizeLimit]
when_omitted:
  kind: value
  value: "no"
---

Don't set it on aircraft: players get the enter cursor, but the vehicles can't get in. To carry vehicles by air, use a [`Carryall`](/keys/carryall/).

A transport can enter another one with all its passengers and takes up only as much room as its own [`Size`](/keys/size/#scope-aircrafttype) specifies. To prevent this, give it a `Size` above the [`SizeLimit`](/keys/sizelimit/) of the other transport.
