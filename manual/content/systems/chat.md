---
title: Chat and allies
summary: "How players write to each other, make alliances and share control of their units, and how long messages are visible."
category: multiplayer-networking
keys:
  - MessageDelay
  - TextBackgroundColor
related:
  - type: system
    id: observers
  - type: system
    id: leaving-a-match
  - type: system
    id: reconnect-dialog
  - type: format
    id: spawn-ini
  - type: format
    id: keyboard-ini
  - type: command
    id: ChatToAll
  - type: command
    id: ChatToAllies
  - type: command
    id: fixed:multiplayer-message
  - type: command
    id: Diplomacy
  - type: command
    id: ToggleAlliance
  - type: command
    id: GrantControl
---

What players can do during a match depends on how it was started:

| Feature | Skirmish | LAN game | Multiplayer game from a client |
| --- | --- | --- | --- |
| [Chat](/systems/chat/#chat) | No | Yes | Yes |
| [Diplomacy panel](/systems/chat/#diplomacy-panel) | Yes | Yes | Yes |
| [Making and ending alliances](/systems/chat/#alliances) | No | If the host checks "Allies allowed" | With `AlliesAllowed=yes` in the [launch file](/formats/spawn-ini/) |
| [Shared control](/systems/chat/#shared-control) | No | No | With `SharedControl=yes` in the [launch file](/formats/spawn-ini/) |

In missions, none of this is available. Alliances there come from the [map](/systems/mission-settings/#mission-houses) and from [triggers](/mapping/actions/taction-make-ally/).

## Chat

In multiplayer, players can write to each other during the match. The hotkey determines who gets the message:

| Message to | Hotkey | Who gets it | How it is shown |
| --- | --- | --- | --- |
| Everyone | [Message to All](/commands/chattoall/) | All players and observers | `Name: text` |
| Allies | [Message to Team](/commands/chattoallies/) | All players that the sender is allied with, even if they haven't allied back | `Name [to team]: text` |
| One player | [Function keys](/commands/fixed-multiplayer-message/) | Only this player or observer | `Name [to Recipient]: text` |
| Observers | [Message to Team](/commands/chattoallies/), pressed by an observer | All other observers | `Name [to observers]: text` |

Observers can't write to a single player. Defeated players can only write to everyone, unless the match has [coach mode](/systems/observers/).

Enter sends the message, and Esc discards it. A long message is sent in several parts, and the first ones are sent while the player is still typing. Hotkeys don't work during this time.

The sender always sees the message, even if nobody gets it. In a match with `QuickMatch=yes` in the [launch file](/formats/spawn-ini/), numbers such as `Player 2` replace the names.

To stop seeing someone's messages, use Mute in the [diplomacy panel](/systems/chat/#diplomacy-panel).

## Messages

Chat appears at the top left of the map view. The game shows its own messages there too, such as low power or a defeated player, in missions as well as in matches:

```ini title="rules.ini"
[AudioVisual]
MessageDelay=.6         ; float, 1 is 14.4 seconds at any game speed
```

```ini title="sun.ini"
[Options]
TextBackgroundColor=12  ; integer, color number up to 255, 0 is no background
```

Each new message plays the sound [`IncomingMessage`](/keys/incomingmessage/).

There is room for six lines, including the one that the player is typing, and a long message needs several of them. When there is no room left, each new line removes the oldest one, so a message can disappear before its time is over.

`TextBackgroundColor` is an option of each player, but the menus don't have it.

## Diplomacy panel

In skirmishes and multiplayer, the [Diplomacy](/commands/diplomacy/) hotkey opens a list of the players, the AI and the observers. The match goes on while it is open. The hotkey, Tab, Esc or the Close button closes it.

| Column | What it is for | Available in |
| --- | --- | --- |
| Kills | How many units and buildings this player has destroyed or captured, as on the [score screen](/systems/leaving-a-match/#score-screen) | Skirmish and multiplayer |
| Alliance: Yours | Check the box to ally with this player. Clear it to end the [alliance](/systems/chat/#alliances) | Skirmish and multiplayer, but can only be changed in multiplayer |
| Alliance: Theirs | Shows whether this player has allied with whoever opened the panel | Skirmish and multiplayer |
| Control: Give | Check the box to give [shared control](/systems/chat/#shared-control) to this player. Clear it to take it back | Multiplayer with shared control |
| Control: Given | Shows whether this player has given shared control to whoever opened the panel | Multiplayer with shared control |
| Chat: Send | Clear the box to exclude this player from messages you send to everyone, allies or observers. Private messages still arrive | Multiplayer |
| Chat: Mute | Check the box to hide all messages from this player, even private ones | Multiplayer |
| Latency | How long data takes to get to this player and back, in milliseconds. A red `!` means that the game [had to wait](/systems/reconnect-dialog/) for this player | Multiplayer, always shows `-` in a skirmish |

If a box for alliances or control is gray, point at it to see the reason. Defeated players have a gray name. AI players have no boxes for chat.

The other player isn't told about Send and Mute. Both are reset when a match starts or a saved game is loaded.

## Alliances

In multiplayer, players can make and end alliances during the match. This only works between human players, so players can't do it in a skirmish.

An alliance has two sides. When a player allies with another one, the first player's units stop attacking the other player's units, unless they are ordered to [force-fire](/systems/target-selection/). The other player's units go on attacking until that player allies back. But if one of them ends the alliance, it ends for both. All players see a message each time.

There are two ways to make or end an alliance:

- the box under "Yours" in the [diplomacy panel](/systems/chat/#diplomacy-panel)
- the hotkey [Alliance](/commands/togglealliance/), while a unit or building of the other player is selected. If there are several, the first one counts

This needs the following:

- The match allows it, with "Allies allowed" in the LAN menu or `AlliesAllowed=yes` in the [launch file](/formats/spawn-ini/). Both are off by default. Without them, players can't end alliances either.
- Neither of the two is an observer or has been defeated.
- For a new alliance, there is still at least one undefeated player left with whom they aren't allied. So if there are only two players and no AI, they can't ally.

If the AI [takes over](/systems/leaving-a-match/) for a player who has left, the others can no longer change their alliances with this player.

When a player is defeated and all others are allied with each other, the match normally [ends](/systems/leaving-a-match/#match-end).

[Triggers](/mapping/actions/taction-make-ally/) can make and end alliances in every kind of match, even if the players can't. The action also needs an enemy who is left.

### Starting alliances

The menus of the game have no teams. There are two other ways to ally players from the start:

- A client enters the alliances in the [launch file](/formats/spawn-ini/).
- The map sets [`Allies`](/keys/allies/) for its starting positions. This works in every skirmish and multiplayer game on this map.

Both can include the AI, and work even if the match doesn't allow players to change alliances. Each entry only works in one direction, so enter the alliance for both sides.

For matches with human players and AI on the same team, set `Paranoid=no`, or the AI [can turn against its allies](/systems/base-attacked/#ai-alliances).

### Shared with allies

A player who has allied with another one helps them in these ways, even if the other player hasn't allied back:

- The other player normally [sees](/systems/map-visibility/#allies) what the player's units and buildings see.
- The player's [gates](/systems/walls-and-gates/#gates) open for the other player's units.
- The player's [engineers](/systems/capture/#engineers) can repair the other player's buildings, and units with a [healing weapon](/systems/repair/#healing-weapons) heal the other player's units.

If the alliance is mutual, both players can also:

- [build next to](/systems/base-adjacency/#building-next-to-allies) the other's buildings, if the match allows it
- use the other's [transports and carryalls](/systems/transports/)
- use the other's [service depots, hospitals and armories](/systems/repair/) and [landing pads](/systems/aircraft-operations/#landing-pads)
- unload harvesters at the other's [refineries](/systems/harvesting/#choosing-a-refinery), and still get the money themselves
- see the other's [cloaked](/systems/cloaking/#visibility) units and buildings
- give each other [shared control](/systems/chat/#shared-control)

Allies don't share credits, power, prerequisites or superweapons. Explosions still damage allied units, unless the warhead has [`AffectsAllies=no`](/systems/warheads/#allies).

## Shared control

With shared control, a player lets an ally command the player's units and buildings, and can still command them too. This only works in multiplayer games that a client starts with `SharedControl=yes` in the [launch file](/formats/spawn-ini/). The default is `no`. All players need the same value in their files, or the match can go out of sync.

The other player has to be human, and the [alliance](/systems/chat/#alliances) mutual. Neither of them can be an observer or defeated. There are two ways to give control:

- the box under "Give" in the [diplomacy panel](/systems/chat/#diplomacy-panel)
- the hotkey [Grant Control](/commands/grantcontrol/), while a unit or building of the ally is selected. If several are selected, the first one counts. The hotkey has no default key

The same box or hotkey takes control back. Both players see a message each time. Shared control only works in one direction: if two players want to command each other's units, both have to give it.

The ally can then select these units and buildings like their own, even together with their own. They can give the usual orders, such as move, attack, guard, deploy, enter a transport, use the abilities of infantry or set a rally point. They can also pack up buildings that turn into a vehicle, but a Construction Yard only if the match allows it. Only the owner can:

- build units and buildings
- sell units, buildings and walls
- repair buildings in Repair Mode or switch them off
- choose the primary building
- use superweapons

Shared control ends when one of the two ends the alliance, is defeated, or leaves and the AI takes over. A new alliance doesn't bring it back, so the player has to give control again.
