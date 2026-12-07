---
key: LeaveTransportSound
summary: The sound a transport plays when a passenger gets out as it unloads.
see_also: [EnterTransportSound, Passengers, "system:transports"]
when_omitted:
  kind: value
  value: none
---

```ini title="rules.ini"
[MYAPC] ; a UnitType registered in [VehicleTypes]
Passengers=5
LeaveTransportSound=MYAPC_Unload ; a sound ID registered in SOUND.INI
```

A transport plays this sound at its own position each time a passenger gets out onto the map while it unloads. A vehicle transport unloads when it deploys, and an aircraft transport after it lands. The transport's value is used; a passenger's own `LeaveTransportSound` plays nothing when it gets out.

A passenger that finds no cell and goes back aboard plays no sound. Nor do these:

- a carryall setting down the vehicle it carries;
- an aircraft transport dropping a passenger by parachute;
- passengers escaping a destroyed transport.

A name that matches no sound ID is ignored and the sound set earlier stays. Writing `none` therefore cannot clear a sound that an earlier rules file set.
