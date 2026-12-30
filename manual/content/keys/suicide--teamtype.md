---
key: Suicide
scope: teamtype
label: Team types
summary: The team follows its script when it is attacked, and its units don't fight back.
section: ai-team-production#teams-under-attack
see_also: [Annoyance, Reinforce, "system:target-selection"]
when_omitted:
  kind: value
  value: "no"
---

The units don't destroy themselves. They attack the targets of the script. While they move, the AI's units don't look for other targets, but on other missions they do.

Set it for a team that has to get to a waypoint. A team with `no` can turn on an attacker during [Move to waypoint](/mapping/missions/tmission-move/), and then go on with the next mission without having been at the waypoint.
