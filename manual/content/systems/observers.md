---
title: Observers
summary: "How a client adds players who only watch a match, what observers and defeated players see, and what coach mode changes."
category: multiplayer-networking
keys: []
related:
  - type: format
    id: spawn-ini
  - type: format
    id: save-games
  - type: system
    id: map-visibility
  - type: system
    id: cloaking
  - type: system
    id: chat
  - type: system
    id: leaving-a-match
  - type: system
    id: sidebar
  - type: system
    id: veterancy
---

An observer is a human player who only watches a match. They have no units, buildings or starting position, and see nearly everything on the map. Only a client can add observers, because the skirmish and LAN menus of the game have no option for it.

For example, this [launch file](/formats/spawn-ini/) lets the player watch two AI players:

```ini title="spawn.ini"
[Settings]
Scenario=spawnmap.ini   ; the map file
AIPlayers=2

[IsSpectator]
Multi1=yes              ; the only human player
```

## Adding observers

- **Number:** the numbers of `Multi1` to `Multi8` depend on the colors in the launch file, not on the order of the sections. See [Client launch file](/formats/spawn-ini/#player-order) for the details. All players need the same entries. In a [launch request](/formats/launch-request/), each player has a field `observer` instead.
- **Human players only:** an AI player can't be an observer.
- **Places:** an observer takes one of the eight places of a match, but no starting position on the map. Four players and an observer can use a map for four.
- **Color:** if the client sets the colors, every human player needs a different one, including observers.
- **Country:** it determines how the observer's sidebar looks and which EVA they hear. The observer never gets units or buildings that the map gives to this country.
- **Alliances:** an observer can't have allies.
- **Effect on the match:** observers count as human players for the number of [random crates](/systems/crates/#random-crates) at the start and for [`CompEasyBonus`](/keys/compeasybonus/), which can make the AI harder.
- **Connection:** if an observer's connection is slow or lost, [the match waits](/systems/reconnect-dialog/) as for any other player.

Nobody can join as an observer after the match has started. When a client loads a [saved multiplayer game](/formats/save-games/), returning observers have to be observers again, and nobody else can become one. Observers can also be missing.

## View

The observer's view normally begins at the starting position of a random player. The whole map is visible, and shroud and fog never grow back.

- **Radar:** always on, even without a radar building, and shows the units and buildings of all players, including cloaked and underground units.
- **Cloaked units and buildings:** translucent, and can be selected.
- **Names, pips and rank symbols:** visible for all players, as if they were [allies](/systems/band-selection/#marks).
- **Power:** select a building with [`Power`](/keys/power/) above `0` to see the power output and drain of its owner.
- **Production:** select a factory to see the cameo of what its owner is building in the same production queue. Another factory may deliver it.
- **Money:** not shown. In place of the credits, the observer sees how long the match has lasted. The rest of the [sidebar](/systems/sidebar/) is empty.
- **Kills:** in the [diplomacy panel](/systems/chat/), for each player. Players can see who is watching there.

Observers can't see units and buildings with [`Invisible=yes`](/keys/invisible/), and they see [disguised](/systems/capture/#disguise) infantry in its disguise.

EVA is mostly silent and there are no radar events for attacks, so an observer gets no alert when a battle starts, unless a trigger on the map creates a radar event. They do see the messages when a player is defeated or leaves, or when human players make an alliance.

## Controls

An observer can select the units and buildings of all players, but only one at a time, and can't give orders. These help to follow the match:

- The [Follow](/commands/follow/) hotkey keeps the view on the selected unit.
- The view bookmarks work as for a player. Control groups don't.
- In multiplayer, observers can [write](/systems/chat/) to everyone or only to the other observers.

There is no way to switch to what a single player sees.

In multiplayer, an observer can also change the [game speed](/systems/game-options/), which affects everyone.

## Coach mode

Players who [are defeated](/systems/leaving-a-match/) while a multiplayer match goes on can watch the rest of it. Normally they then see as much as an observer. To let them help their allies without seeing the whole map, set `CoachMode=yes` in the `[Settings]` section of the launch file:

| Defeated players | Without coach mode | With coach mode |
| --- | --- | --- |
| Map | See the whole map | Only see what they have explored and what their allies see. Shroud and fog can grow back |
| Cloaked enemy units and buildings | See them | Normally don't see them |
| Radar | Always on | Normally off, unless the map has [`FreeRadar=yes`](/keys/freeradar/) |
| Messages | Can only write to everyone | Can also write to their allies or to a single player |

- Coach mode applies to all defeated players of the match. You can't make somebody a coach from the start.
- With [`AllyReveal=no`](/keys/allyreveal/), coaches normally don't see what their allies see.
- A coach can't give orders to allied units, even with [shared control](/systems/chat/#shared-control).
- Use the same value in the launch file of every player, or some defeated players see more than others. A saved game keeps its own value when it is loaded.

Coach mode has no effect on observers. It can't be turned on in the menus of the game.

## When the match ends

Observers don't count as players, so the match [ends](/systems/leaving-a-match/) as it would without them. They see the score screen like the players, but aren't on it. They are missing from the [match statistics](/formats/stats-dmp/) too, and an observer's game doesn't write any.

If all human players are observers, the match normally ends when only one AI player or one alliance is left. With [`Paranoid=yes`](/keys/paranoid/), the AI players make alliances during the match, so several of them can be left at the end if they defeat the others together. A match in which all AI players are allied from the start, or with fewer than two of them, normally never ends, and the observer has to leave it.

An observer can't surrender, only leave. In multiplayer, the match goes on when an observer leaves or loses the connection, but nobody can save it anymore, and autosaves stop too.
