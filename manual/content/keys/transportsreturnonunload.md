---
key: TransportsReturnOnUnload
summary: Transports leave the team after the script mission Unload.
see_also: [Passengers]
when_omitted:
  kind: value
  value: "no"
---

Despite the name, the transports don't return to where they came from. They leave the team regardless of the number that [Unload](/mapping/missions/tmission-unload/) has in the script. To choose this for each script, use `no` here and `8,2` in the script.

To send a transport back, use `no` and `8,1`, so that only the passengers leave the team. After that line, add a [Move to waypoint](/mapping/missions/tmission-move/) mission for the transport.
