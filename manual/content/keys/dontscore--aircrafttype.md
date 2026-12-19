---
key: DontScore
scope: aircrafttype
label: Scoring exemption
see_also: ["system:capture", "system:multiplayer-score-screen", "system:veterancy"]
when_omitted:
  kind: value
  value: "no"
---

`DontScore=yes` keeps an object out of its house's object totals and both [`BuildLimit`](/keys/buildlimit/) tallies. It applies to buildings, vehicles, aircraft and infantry. When the object is destroyed, it gives no score, kill count, destruction statistic, or veterancy to its attacker. It still counts as a loss for its owner and still runs the usual destruction handling.

Capturing the object still gives the new owner score equal to the object's cost, but it does not add a kill to that house's count. The object remains outside both houses' object totals after the capture.
