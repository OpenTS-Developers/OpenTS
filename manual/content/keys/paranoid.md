---
key: Paranoid
summary: Lets all AI players ally with each other against the human players when an AI is defeated or human players ally.
section: base-attacked#ai-alliances
see_also: [MaxIQLevels, IQ]
when_omitted:
  kind: value
  value: "yes"
---

In missions, two trigger actions can cause this:

- [Make ally...](/mapping/actions/taction-make-ally/), if it allies the player with a house that isn't neutral
- [Destroy all of...](/mapping/actions/taction-house-destroy-all/), if it defeats a house of the AI whose [`IQ`](/keys/iq/) is the same as [`MaxIQLevels`](/keys/maxiqlevels/)

After one of these, neutral houses are the player's enemies too. In skirmish and multiplayer, houses with [`MultiplayPassive=yes`](/keys/multiplaypassive/) stay neutral, and an alliance with them doesn't cause anything.
