---
title: Command line options
summary: How to start the game with options, such as in a window or with another folder, and a list of all options.
category: getting-started
source_files:
  - code/init.cpp
  - code/startup.cpp
related:
  - type: system
    id: developer-mode
  - type: using
    id: game-data
---

## Adding options

Options go after the name of the program, with spaces between them. To use them every time, create a shortcut to `Game.exe`, open its properties, and add the options at the end of "Target":

```text title="Target"
"D:\Games\OpenTS\Game.exe" -WIN -1280x720
```

If the path is in quotes, the options go after the closing quote. The same line also works in the Command Prompt and in a batch file.

- Uppercase and lowercase don't matter, and normally neither does the order. If you enter the same option twice, the last one counts.
- Write a value directly after the `=`, without spaces: `-USERDIR=Player1`.
- Put a path with spaces in quotes: `-DATADIR="D:\Games\Tiberian Sun"`. Don't add a backslash before the closing quote, or the options after it become part of the path.
- For [`-DATADIR`](/using/command-line/#data-directory) and [`-USERDIR`](/using/command-line/#user-directory), a path such as `Player1` starts in the folder of the program.

Use the list on this page, not the help that the game shows with [`-?`](/using/command-line/#help). That one is still from the original game.

There is no option that skips the movies at the start. Players can skip them with Escape. They aren't played if a [launch request](/formats/launch-request/) or a [client](/formats/spawn-ini/) starts a mission or match directly.

## Troubleshooting

The game ignores options that it doesn't know, without a message, unless they start with `-X`. If an option does nothing:

- Look at the line `Options` near the top of the [debug log](/using/debug-logging/). It shows the options that the game was started with.
- Compare the name with the list. `-WINDOW` and `/WIN` do nothing. Only `-WIN` works. All options start with a dash, except for `FROMINSTALL`, `PLAYTEST`, `/?` and `/h`.
- Check that it isn't in the group [Debug build only](/using/command-line/#debug-build). These options don't work in `Game.exe`, only in `GameD.exe` from a [Debug build](/using/build-and-run/).
- For the [resolution](/using/command-line/#resolution), check `sun.ini`, because the size in this file is used instead.

If the game closes immediately, another copy may already be [running](/using/command-line/#multiple-instances), or an option that starts with `-X` is wrong.

## -X options

You can combine the options that consist of `-X` and one letter: `-XCQ` is the same as `-XC -XQ`.

With a letter that isn't in the list, the game doesn't start. A Debug build then shows `Invalid option switch.` in its console, but a Release build normally closes without a message. This also happens if you use one of the letters for the Debug build in a Release build.
