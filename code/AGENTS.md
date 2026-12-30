# Engine source instructions

These rules add to [`../AGENTS.md`](../AGENTS.md). "Source changes" there has the general rules for code, [`../docs/STYLE.md`](../docs/STYLE.md) the code style, and [`../docs/BUILDING.md`](../docs/BUILDING.md) the commands for building and testing.

If players or modders can notice your change, the manual has to be updated too. The skill [sync-opents-manual](../.agents/skills/sync-opents-manual/SKILL.md) says how.

## Comments

These rules add to `## Writing prose` in the root `AGENTS.md`.

Write comments the way a programmer leaves a note for the next one: short, plain, and only where the code doesn't already say it. Most lines need none, but don't leave out what somebody would get wrong without it. "We" is fine: "We process one set of cells at a time". Don't copy the style of Westwood's comments, not even in their files.

Write a comment for:

- something surprising, such as a workaround, an old bug that has to stay, or a name that misleads;
- the reason for a check, a value or a step that looks unnecessary or odd;
- a unit or a range, such as leptons per frame or 0 to 1;
- what the caller has to know, such as what has to be called first, who frees the result, or what an empty result means;
- the steps of a function with more than about 60 lines. A short heading above a group of lines helps to find the place: "Draw the caption.", "Restore the physics simulation." Shorter functions need no headings.

Leave out what the name already says, what a single line does, how a calculation works out, and why the design is good. If a comment only repeats the name in other words, delete it.

If a line needs a comment, give the reason, not what the line does:

```diff
-// Check if the song is repeating, and start it again.
+// If repeat was turned on too late, the stream still ends, so start the song again.
 if (!Current.Is_Null() && Current.Is_Finished()) {
```

How to write it:

- Use the words of the code and the game. Don't invent a term or a picture for something that has a name: "at the end of the frame", not "at the frame boundary"; "the player", not "the seat"; "packets", not "traffic". A unit "loses speed". It doesn't "bleed it off".
- For things in the game, use the words in `manual/WORDS.md`.
- Tell the caller directly what to do: "Call this regularly", not "Has to be called regularly".
- "Also" only adds another fact. "The current song uses the new setting", not "also for the song that is playing".
- Read the comment aloud. If you wouldn't say it like that to a colleague, rewrite it.
- Most comments have 5 to 15 words. One sentence is usually enough. Say what happens before you say why. Write two short sentences instead of joining them with a semicolon.
- Align comments at the end of neighboring lines with tabs.
- Use `//` everywhere, including at the end of a line. Keep one-line comments on one line and break longer ones at about 100 columns (a tab is 4).
- Use `///` only for the XML banner of a function, in the `.cpp` file.

### Fields

A field needs a comment only if its name doesn't say what a value means: its unit, a special value, or a name that misleads. "Per facing. If this is 0, the first walk frame is used." Don't list what the code does with the field. One comment can stand above a group of fields. If a field is only read from the INI file, saved and added to the checksum, but nothing else uses it, write "Unused."

### Function banners

Most functions need no banner. Write one if somebody who calls the function could use it wrongly or misunderstand the result without it, for example if:

- true doesn't mean that the work is done, only that it was accepted;
- it deletes or overwrites something that the name doesn't mention;
- it only works at a certain time, in some game modes or for some players;
- something else has to be called before or after it.

Look through the public functions of a file for these cases. Private functions and helpers inside a `.cpp` file almost never need a banner.

Write it for the caller, who won't read the code: what the function is for if the name doesn't say it, what to call first, what a special value means. Don't describe how the function works. If a step inside needs an explanation, put a `//` comment at that step. If a private function needs an explanation, a `//` line above it is enough.

Put the banner above the definition. The declaration in the header gets no comment. Add a `<param>` line only for a parameter that needs an explanation.

Don't repeat the name: `Pause` doesn't need "Pauses the current song". Leave that part out, even if only half a sentence such as "Returns seconds" is left. Don't list who calls the function, not even as an example.

One sentence is the normal length, and two are the limit. Keep only what a caller would get wrong. For a function that saves at once in the campaign but only queues the save in multiplayer, "In multiplayer, true only means that the request was accepted" is enough.

```diff
 /// <summary>
-/// Rebuilds the subzone graph around a changed cell.
-/// A wall going up, a crater or a collapsed cliff only disturbs the subzones in its own
-/// neighborhood, so this routine tears down and refills just that patch at each level instead
-/// of rebuilding the map. Any bridge or tunnel connection reaching into the patch is hooked
-/// back up, and the path search is reset afterwards, since the subzone numbering it had been
-/// working from has moved underneath it.
+/// Call this after the passability of a cell has changed. Call Update_Cell_Zone first.
 /// </summary>
-/// <param name="cell">The cell whose terrain has changed.</param>
 void MapClass::Update_Cell_Subzones(Cell const & cell)
```

### Examples

```diff
-/// <summary>Checks whether packet decoding completed without error.</summary>
 bool DecodeResult::Succeeded(void) const noexcept

-// Pending events keep packet decoding transactional until every byte is validated.
+// Store events as `PendingEvent` objects until the entire packet has been checked, so that nothing from a damaged packet is executed.
 struct PendingEvent

-/*
- * This is the levitator's vertical velocity, expressed in leptons per frame. Hover_AI
- * steps the unit's height by it, adds lift while the unit is below its hover height,
- * subtracts gravity, and scales it back each frame so that the hovering settles
- * instead of oscillating.
- */
+// Vertical speed in leptons per frame, despite the name.
 double Dampen;
```

### Replacing old comments

Remove our old comments from the file before you write new ones, so that their wording and their mistakes don't get into yours. Write the new ones from the code alone. Then look at the old ones once more: if one had a fact that a reader needs and can't see in the code, check it and add it in your own words.

If you find a bug, report it instead of describing it in a comment.

### Westwood's comments

Don't change Westwood's own comments, not even a typo or a line break. They will be replaced by a more exact version later. If one of them is wrong, add a `//` line below it. Otherwise add nothing to them.

All comments in `/* */` are theirs, including the function banners. Ours use `//` or are XML banners with `///`. Some of the `//` lines are theirs too: if you aren't sure, search for the text in the source that Westwood released, such as Red Alert.

When you add an entry to one of their lists, such as an enum, add your comment to it the way they did, with `//`.
