---
title: End of a match
summary: "When players are defeated, when a match ends, what happens to the base of a player who leaves, and how the score is calculated."
category: multiplayer-networking
keys:
  - DontScore
  - Insignificant
related:
  - type: format
    id: spawn-ini
  - type: system
    id: reconnect-dialog
  - type: system
    id: observers
---

In skirmish and multiplayer, a match normally goes on until only one side is left. In missions, [triggers and team scripts](/systems/trigger-springing/#winning-and-losing) determine who wins and loses.

## Defeat

When a player, human or AI, is defeated depends on the Short Game option:

- **With Short Game:** when they have no buildings and no vehicle from [`BaseUnit`](/keys/baseunit/), such as an MCV. Other units don't help.
- **Without Short Game:** when they have no buildings and no units. With a [harvester truce](/systems/harvesting/#harvester-truce), vehicles from [`HarvesterUnit`](/keys/harvesterunit/) don't help either.

With `Insignificant=yes`, a unit or building doesn't keep its owner in the match. This is useful for light posts, for example:

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
Insignificant=no        ; boolean, yes: ignored when checking for defeat
```

A unit or building with [`DontScore=yes`](/keys/dontscore/) doesn't keep its owner in the match either.

Walls are always ignored. With Short Game, so are [buildings that can turn into a vehicle](/systems/deploying/#deployed-vehicles), except those with `ConstructionYard=yes`. Units inside a transport count, even if it belongs to an ally.

Countries with [`MultiplayPassive=yes`](/keys/multiplaypassive/), such as Neutral, aren't defeated this way.

When a player is defeated, all their remaining units and buildings are normally destroyed. With Short Game, that can be a whole army. If the match goes on, the player can [watch](/systems/observers/) the rest of it.

### Short Game

Short Game is a checkbox in the skirmish menu and in the LAN lobby, and `ShortGame` in the [launch file](/formats/spawn-ini/) of a client. The trigger actions [Enable Short Game](/mapping/actions/taction-enable-short-game/) and [Disable Short Game](/mapping/actions/taction-disable-short-game/) change it during a match. There is no setting for it in `rules.ini`.

## Match end

When a player is defeated, the match normally ends in these cases:

- Only one player is left, or all remaining players are allied with each other. AI players count too, but neutral countries and observers don't.
- No human player is left, even if several AI players are still fighting. So a skirmish ends when the player is defeated. If all human players are [observers](/systems/observers/#when-the-match-ends), it goes on.

Everyone who hasn't been defeated wins. Defeated players win with them if one of the winners is a human ally. If only AI allies are left, defeated players lose.

With [`Paranoid=yes`](/systems/base-attacked/#ai-alliances), the defeat of an AI player also ends all alliances between the AI and human players. Players then have to defeat their former AI allies too.

Triggers on the map can also end a match, with actions such as [Winner is...](/mapping/actions/taction-win/). The losers then count as defeated on the score screen, but keep their units and buildings.

When the match has been decided, it normally goes on for the time in [`SavourDelay`](/keys/savourdelay/) before it ends.

## Leaving

Abort Mission in the options menu offers two ways to end the match early, Surrender and Abort. Observers and defeated players can only use Abort.

| Action | Type of match | Units and buildings | Can watch the rest | [Score screen](#score-screen) |
| --- | --- | --- | --- | --- |
| Surrender | Skirmish | Destroyed after the time in [`SavourDelay`](/keys/savourdelay/) | No, the match ends | Yes |
| Surrender | Multiplayer | Destroyed after the time in `SavourDelay` | Yes, if the match goes on | Yes, at the end of the match |
| Abort | Skirmish | The match is over | No | No |
| Abort | Multiplayer | Destroyed or taken over by the AI | No | No |

Closing the window or pressing Alt+F4 works like Abort, but without a question. This also applies to missions.

After a match from the game's own menu, the player returns to the menu. After a match that a client has started, the game closes.

### Takeover by the AI

When a player leaves a multiplayer match or [loses the connection](/systems/reconnect-dialog/), the type of match determines what happens to their base:

- **LAN match from the menu:** the AI takes over.
- **Match from a client:** depends on `AutoSurrender` in the [launch file](/formats/spawn-ini/). With `yes`, the default, the units and buildings are destroyed as after a surrender, and the player is normally defeated. With `no`, the AI takes over. The setting has to be the same for all players, or the match goes out of sync when somebody leaves.

The AI gets the units, buildings and money, and plays on under the player's name. Anything in production is canceled and refunded. Its enemies still have to defeat it to win.

After somebody has left, the match [can't be saved](/formats/save-games/) until the players load a saved game of it.

## Score screen

Everyone who is still there at the end of the match sees the score screen, unless the client or the map [skips it](#skipping-the-score-screen). It has a row for each player, including the AI and defeated players, but not for observers. Undefeated players come first, and in both groups the player with the higher score is above the others.

```ini title="rules.ini"
[SOMETECHNO]            ; TechnoType
DontScore=no            ; boolean, yes: no points, kills or experience
```

| Column | What it shows |
| --- | --- |
| Losses | How many units and buildings of the player were destroyed or captured. Sold buildings don't count, but normally everything that is destroyed when the player is defeated does. Destroyed buildings with `Insignificant=yes` don't count |
| Kills | How many units and buildings the player destroyed or captured, including their own and allied ones, but not destroyed buildings with `Insignificant=yes` or anything with `DontScore=yes` |
| Economy | How many credits the player spent, including repairs, as a percentage of the highest amount that a player spent |
| Score | The points of the player |

Players normally get points for these things:

| Reason | Points |
| --- | --- |
| Destroying or capturing a unit or building | What it costs its owner. Destroying something with `DontScore=yes` gives no points, but capturing it still does |
| Unloading Tiberium | 5 for each unit of Tiberium, regardless of its type and even if the silos are full |
| Not being defeated | Half of the average points of all other players, at least 100 |

Losses don't cost any points. If a player has fewer points than the player in the next row, the game raises the first player's score to a random number above the second player's score. So the winner can have more points than they earned.

Mods can change the background, `MPSCORE.PCX`, but not the columns or the points. The game centers the image without scaling it, and the table is in the 640×400 pixels in the middle. Each row has the color of its player, so all colors have to be readable on the background.

### Skipping the score screen

Clients can skip the score screen with `SkipScoreScreen=yes` in the [launch file](/formats/spawn-ini/), and maps with [`SkipScore=yes`](/keys/skipscore/).
