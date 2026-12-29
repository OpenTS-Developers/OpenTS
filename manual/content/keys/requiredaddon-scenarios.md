---
key: RequiredAddOn
summary: Whether a mission is played with Firestorm (1) or without it (0).
section: mission-settings#basic-settings
see_also: [SpeechSide, Name]
when_omitted:
  kind: context-dependent
  note: "`0` in a mission. In skirmish and multiplayer, the game that was started."
---

In a mission, this setting alone turns the rules, artwork and other files of Firestorm on or off, regardless of what the player has chosen in the menu. With `1`, the mission only loads if Firestorm is installed.

The name and briefing of a mission with `1` can be in [`mission1.ini`](/systems/campaign-progression/) instead of `mission.ini`.

Leave it out of maps for skirmish and multiplayer. It doesn't turn Firestorm on or off there, but a saved game uses it when it is loaded. With `RequiredAddOn=0`, a match that was started with Firestorm then goes on without it.
