---
key: Priority
scope: teamtype
label: Team types
summary: The team can take units from teams with a lower number.
section: ai-team-production#recruiting
see_also: [Max, Recruiter]
when_omitted:
  kind: value
  value: "7"
---

Teams with the same number don't take units from each other.

If the base of the AI is attacked, a team with a `Priority` below [`SuspendPriority`](/keys/suspendpriority/) can lose all its units. A team that has to continue its attack needs a `Priority` that is at least as high as `SuspendPriority`.

`Priority` doesn't influence which team the AI creates or completes first.
