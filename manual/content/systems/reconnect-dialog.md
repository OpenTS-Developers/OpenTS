---
title: Connection problems
summary: "Why a multiplayer match stops to wait for a player, doesn't start or goes out of sync, and what the players can do."
category: multiplayer-networking
keys: []
related:
  - type: using
    id: out-of-sync-reports
  - type: format
    id: save-games
  - type: format
    id: spawn-ini
  - type: system
    id: network-packet-validation
  - type: system
    id: network-synchronization
  - type: system
    id: chat
---

These problems only happen in matches between several human players, in a LAN or started by a client. The match also waits for observers, and they can vote. The AI doesn't have a connection, so it never causes a wait.

## Waiting for a player

The match can only go on when the commands of all players have arrived. If somebody's are missing, it stops. After about 7 seconds, a window opens with the text `Connection to <name> has been interrupted. Attempting to reconnect.` It names the player who was furthest behind at this moment.

If the commands arrive in time, the window closes and the match goes on. Otherwise the player who is furthest behind is removed about 40 seconds after the match stopped, and the others see `Connection to <name> lost!`. In a match started by a client, the [launch file](/formats/spawn-ini/#timeouts) can change this time. With a very short time, the player is removed before the window opens.

Each computer counts down for itself. If somebody else is missing too, the countdown starts again. The window doesn't react for the first few seconds of the countdown.

Removed players can't come back into the match. Their base is normally treated as if they had [left the match](/systems/leaving-a-match/).

### Connection bars

The bar next to each name shows how long ago the game last heard from that player. It is green at first, then turns yellow and red, and gets shorter until it is empty. Your own bar is always green. The bars are only a hint, because they aren't always right for a player who has just gone missing.

**If all other bars are red, your own connection is probably the broken one.** The other players then see the same window and wait for you. When your countdown ends, your game removes the others one after another and goes on without them.

### Voting a player out

Click a name to vote for removing that player without waiting for the countdown. The others see `<name> proposes kicking <name> from the game.` The player is removed when all others have voted, including observers and defeated players who are still in the match. A computer only counts votes that arrive while its window is open, so wait until everyone sees it.

With only two players, one click removes the other one immediately. You can't take a vote back. If the window closes and opens again later, there are no votes anymore.

### Cancel

Cancel ends the match for you. The others aren't told, so they have to wait until their own countdown ends or vote you out.

## Problems at the start

If loading makes no progress for about a minute, the players who haven't finished are removed, and the match starts without them. A client can change this time in the [launch file](/formats/spawn-ini/#timeouts).

After loading, the match waits until everyone is ready. If this takes longer than about 14 seconds, a window opens with the text `Waiting for all players to enter the game....` When its countdown ends, nobody is removed. Instead, the match ends with `Other system not responding!`. To play without the missing player, all others have to [vote them out](/systems/reconnect-dialog/#voting-a-player-out) before that.

### Scenarios don't match

A match ends with `Scenarios don't match.` before the first frame if the game finds differences in the maps, rules, AI files, tiles or match options that the players have loaded. Some settings from `art.ini` are compared too, such as foundations. Give all players the same version of OpenTS and the same files of the mod and the map. The [debug logs](/using/out-of-sync-reports/#different-files) of two players show which files to check. The game doesn't compare every setting, so a match can also start with some differences and go out of sync later.

A match that continues from a saved game normally ends with the same message if the players have loaded different saves.

In a LAN, the lobby already rejects players with another version or with different rules, art or AI files. They see `Game versions incompatible.` or a message that a version is outdated. In a match started by a client, only the client can check this before the start.

In a LAN, `Unable to play; scenario not found.` means that a player doesn't have the [host's map](/systems/starting-forces/#lan-games) and couldn't download it.

## Out-of-sync games

All computers calculate the whole match themselves and regularly compare the results. If they are different, for example because a unit is in another place for one of the players, the match is out of sync. It stops for everyone, and the window `Synchronization Error` opens. This isn't a connection problem, and waiting doesn't help.

One player, the host, decides how to go on. The host has an icon in the list of players. In a match started by a client, the client [chooses the host](/formats/spawn-ini/#the-host). In a LAN, it is the first player in color order, who isn't always the one who created the match. The others can chat until the host has decided.

The list marks players whose results differ from yours as `Desynced`. If only your game is different, you see all others as `Desynced`. `Quit` means that the player has left, or that their connection was lost for 25 seconds.

### Continue

Everyone plays on with the players whose games are the same as their own, and all others are removed. If one of three players is `Desynced` for both others, those two continue their match, and the third one plays on without them. With two players, each of them plays on without the other.

The bases of the removed players are normally treated as if they had [left the match](/systems/leaving-a-match/).

### Load Game

The host chooses a saved game of this match, and it is loaded for all players after 5 seconds. Choose one from before the problem started. If the match then ends with `Scenarios don't match.` or goes out of sync again, try an older one.

The button is gray if the host has no saved game of this match. There are three ways to get one, but none of them works after a player has left:

- Any player uses Save in the options menu during the match, which saves it for everyone.
- The client turns on [automatic saves](/formats/spawn-ini/#automatic-saves) in the launch file.
- A trigger on the map uses the action [Create Autosave](/mapping/actions/taction-create-autosave/).

Each computer loads its own file with the [number of the save](/formats/save-games/#numbered-multiplayer-saves). A player who doesn't have this file, or can't load it, sees `Error loading game!` and leaves the match. The others play on. The save has to be from the same moment for everyone, so don't delete or rename single files. The AI plays for everybody who has left the match since the save.

### Quit

Quit leaves the match. The host can do this immediately, the others after 10 seconds.

If the host leaves while the window is open, the [next player](/formats/spawn-ini/#the-host) becomes the host and can decide.

## Avoiding out-of-sync games

A match can go out of sync if the players have different files or options:

- All players need the same version of OpenTS, the same mod and the same map. Sounds, music and movies can be different. Translated texts can too, unless they are in the rules, art or AI files.
- Don't put files that change the game, such as `art.ini`, into the [archives of a side](/formats/mix/#side-archives), because every player only loads the archives of their own side.
- A client has to write the same match options into the [launch files](/formats/spawn-ini/) of all players.
- All players should use the same platform, [Win32 or x64](/using/compatibility-and-saves/).

If all of this is the same and the match still goes out of sync, it is probably a bug in the game. Please [report it](/using/out-of-sync-reports/).

## Packet received too late

The message `Packet received too late!` ends the match only for the player who sees it. A command from another player arrived after the game had already passed the frame that it was meant for.

## Latency

During a match, the [diplomacy panel](/systems/chat/) shows the connection to each player. `Latency` is the time to that player and back in milliseconds. It is yellow above 150 and red above 300. A red `!` marks a player whom the match had to wait for in the last 30 seconds, for a second or more in total.
