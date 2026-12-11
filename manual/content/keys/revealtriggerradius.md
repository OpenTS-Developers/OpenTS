---
key: RevealTriggerRadius
summary: Default radius in cells for the reveal-around-waypoint trigger action.
see_also: ["system:map-visibility"]
when_omitted:
  kind: value
  value: "5"
---

The [Reveal around waypoint...](/mapping/actions/taction-reveal-some/) action uses this key when its radius field is `0` or less. When the key supplies the radius, a value of `0` or less reveals nothing and a value above `10` acts as `10`.

The reveal is centered on the waypoint's ground level, raised by the bridge height when the waypoint lies under a bridge. With [`RevealByHeight=yes`](/keys/revealbyheight/), cells behind high ground stay covered unless the action line skips the height test, so a waypoint at the foot of a cliff uncovers less than the radius names.
