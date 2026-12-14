---
key: EnterTransportSound
summary: The sound a transport plays when a passenger boards it.
see_also: [LeaveTransportSound, Passengers, IsVehicleTransport, "system:transports"]
when_omitted:
  kind: value
  value: none
---

```ini title="rules.ini"
[MYAPC] ; a UnitType registered in [VehicleTypes]
Passengers=5
EnterTransportSound=MYAPC_Board ; a sound ID registered in SOUND.INI
```

A vehicle or aircraft transport plays this sound at its own position each time an infantry or vehicle passenger boards it. The transport's value is used; a passenger's own `EnterTransportSound` plays nothing when it boards.

No sound plays when a passenger is put aboard any other way: a carryall lifting a vehicle, a reinforcement group created with its passengers already aboard, or a passenger that goes back aboard because it found no cell to unload into. [Transports](/systems/transports/) covers each of these.

A name that matches no sound ID is ignored and the sound set earlier stays. Writing `none` therefore cannot clear a sound that an earlier rules file set.
