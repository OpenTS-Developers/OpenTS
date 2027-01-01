# Manual style

This guide is for everything readers see on the OpenTS manual site: the pages in `content/`, the change notes in `changes/`, the glossary, and the text in their frontmatter. It adds to [Writing prose](../AGENTS.md#writing-prose), which is for everything in the repository, and wins where the two differ. [Page types](PAGE-TYPES.md) adds the rules for key pages, trigger pages, system pages, format pages, change notes and specifications. Read the section for your type of page there.

The readers are modders and people who make missions. They know Tiberian Sun well, have never seen its source code, and may be new to modding. Some come from Red Alert 2 and Yuri's Revenge, which OpenTS is going to support. A page should read as if an experienced modder were telling another one what a setting does and what to watch out for.

## Stop when the reader knows what to set

Most settings are simple, and a simple setting needs at most three sentences. A key page already shows the `summary`, the file, the section, the type of value and the default above the text, and if that says enough, leave the text empty. This is all that the page of `MultipleFactoryCap` has to add:

> With `3`, a fourth factory no longer changes the build time. `0` sets no limit, and `1` turns `MultipleFactory` off.

Write more only where there is something to explain: settings that depend on each other, a result that surprises people, a value that is hard to choose, a crash to avoid. Nothing in this guide asks you to add something to a page that already does its job. **If another rule seems to, this one wins.** Only [specification pages](PAGE-TYPES.md#specification-pages) have to be complete.

When a word or a sentence makes the reader ask "which one?", "why?" or "where does that come from?", **first try to delete it.** Explain it only if the reader would otherwise set something wrong or expect a different result.

## What to keep

Look into everything, and publish only what helps. A detail belongs on the page if the answer to one of these is yes:

- Would a modder write something different in their INI file or map because of it?
- Would they run into it with sensible settings and wonder what is wrong?
- Does it crash the game, break saves or cause a desync that someone could really run into?

These nearly always pass, and are easily lost:

- why a setting seems to do nothing
- the unit of a value, and what `0`, `-1` or a negative number means
- limits and rounding that change the result
- a default that surprises people: it comes from another key, or depends on the type of unit
- which setting wins when two of them disagree
- what readers get wrong: a setting that sounds similar, an obvious workaround with a side effect, or something that most would expect to change and that doesn't

These don't, even when they are true and took effort to find:

- the order of internal checks and what happens within a single frame, unless it changes the result
- unlikely combinations of keys
- what the AI does, if nobody can change it or has to plan for it
- what every player knows
- what every modder knows about the files, such as that a unit with the `Image` of another one uses its settings in `art.ini`, or that in `X,Y,Z` the `Z` is the height
- what readers can work out from the text before it: after "Time between two steps", nobody needs "higher is slower", and if `no` simply turns something off, nobody needs a sentence about it
- what happens if the files of Firestorm are missing: nearly everyone has them. Only [Game data](content/using/game-data.md#firestorm) explains which files it needs. Games in which the player has turned Firestorm off are a normal case.
- what happens when a name is misspelled, has the wrong type or has no section. That is [the same for most keys](content/formats/rules-registries.md), so only mention a crash or something that is different for this key.

If an exception passes the test, say exactly when it applies: "if its TeamType has `Droppod=yes` and the team consists only of infantry". If it doesn't, leave it out but keep the sentence true: make it narrower, or write "usually" or "normally". Don't use these words for something you haven't looked into.

**Bugs don't belong in the manual. Report them separately.** The pages only help the reader get around them:

- **A system page only says how to set it so that it works,** like any other rule: "at least as high as `Range`". It doesn't mention the bug.
- **The page of the key says what goes wrong otherwise,** in one sentence, and only if someone would run into it with normal settings. If the only way around it is a trick, such as a setting on an unrelated unit, give a safe limit instead, or leave it out.
- A bug that affects the whole topic, whatever the reader sets, gets one sentence on the system page.
- Why it happens is on neither.

## Facts

Take them from the source under `code/`, including the places that call it. Other pages, comments and names in the code are not evidence. The one exception is what a change note says about old behavior, which the source no longer shows. If you can't check something, write only what you are sure of.

The name of a setting often comes from its first use. Say what the setting does, and give a typical use only as an example, with "such as".

**Make notes first.** Most mistakes are not wrong facts but lost conditions:

- Who or what does it work for, and what has to be true?
- What does the player see in the end? One check that prevents something isn't enough, because another place may allow it.
- What happens when it fails, when the setting is missing, and later, when something is lost, captured, sold or reset?
- Which cases end differently: the player and the AI, missions and multiplayer, units and buildings?
- When the game picks one of several, which ones can it pick, what does it compare, and which one wins?
- When two players, units or buildings are involved, whose settings count?
- What do `0` and negative numbers do? Does a formula still give the right result with the default, an odd and an even number?

**Write each exception below the fact that it limits,** even the ones that you won't mention. Mark those, with the reason.

Write from these notes, not from an old page. But if a page is short and already clear, keep every sentence that works and change only what is wrong.

**Then check the page against the notes:**

- Take every sentence, including the summary, the tables and the examples, and look for a case that makes it wrong. Did a condition get lost on the way?
- **Go through the exceptions that you left out.** For each one, find the sentence that it limits and make it true without the exception. If your notes say that infantry drowns with an APC, "the passengers get out" is wrong, and "the passengers usually get out" is right.
- For every type of game the page covers, trace what happens in the source if the reader follows the advice. One page suggested an empty `BaseUnit` for a start without an MCV, but in a short game everyone would then lose immediately.
- Try every general rule about units or buildings on the best-known ones of both sides.
- Read the sentences on other pages that link to yours. If they promise something, does your page still have it?

## Facts from other pages

Each fact has one owner, and the subject decides which page that is:

- **About one key:** the page of that key. Examples are special values, and units or buildings that it treats differently.
- **About several keys:** the page of the key that the reader has to change because of it. In the `TurretAnim` of a building with a weapon that charges, `LoopEnd` is also the frame at which the weapon is fully charged, so that belongs to `LoopEnd`.
- **Something that works differently than in Red Alert 2, Yuri's Revenge or Vinifera:** the page about porting from there, [Red Alert 2](content/using/porting-red-alert-2-settings.md) or [Vinifera](content/using/porting-vinifera-mods.md). The page of the key only says how it works in OpenTS.
- **Everything else:** the system page. Examples are settings that have to be changed together, and what the player sees without setting anything.

**For a system page, ask of every sentence:** is it about several settings, or about something the player sees? If not, it belongs on the page of its key, even when it is useful.

If the reader needs a fact from elsewhere to use this page, say it in one sentence and link to the owner. If not, leave it out. If the owner doesn't have it yet, add it there.

Mention another key when this one doesn't work without it, when one changes what the other does, or when picking the wrong one of them is a likely mistake. Say where the other key goes if it isn't obvious: on the weapon, the projectile or the warhead. That the original unit has it too is no reason, and neither is that both use the same global setting.

A system page also explains what players can see in a normal match and wonder about, even if experienced modders know it.

## Order

- Readers see the `summary` first. Open with the next thing they need, which can be a value, a condition or an INI block. Don't repeat the `summary` or the name of the key in other words: "Makes the weapon a railgun" says nothing about what a railgun does.
- Easy and common things come first, rare ones at the end.
- **Put a condition next to the rule it belongs to.** When several settings are needed for something to work, mention them together.
- A section has to make sense to someone who comes straight to it from a search. It doesn't have to repeat the whole setup.
- One subject per paragraph. A single sentence is fine.
- Use a list for three or more things to pick from or check, and a table to look things up. Otherwise write sentences.
- Readers often see only a part of a table, so a cell has to make sense with just the heading of its column. Don't invent codes that are explained above the table: two columns with "yes" and "no" are better than one with "also" and "only".
- Use a warning box only for a mistake that is likely with a normal setup, and that crashes the game, breaks something for good or silently fails: `danger` for a crash, a broken save or a desync, `caution` for the rest. Don't give it a title: write `:::danger`, and the site shows "Danger" above the text. Most pages have none. Don't use `note` and `tip`.

## Examples

These rules are for examples. The blocks at the start of a topic, which list all of its settings with their defaults, follow [System pages](PAGE-TYPES.md#system-pages).

- **A value in a sentence is often the whole example:** "Set it to `0` to turn this off."
- **An INI block is a good idea when the reader has to get something right that is hard to describe:**
  - values that have to match each other, such as one number for each entry of another list
  - several sections or files that only work together, such as a new weapon with its projectile and warhead
  - an unusual format, such as the lines of a trigger or a team
- **Show the most ordinary case,** where the text explains the point it is about, and on the page that owns this point. Someone who knows the original rules should think "of course", not "why that?".
- Introduce a block only if its purpose isn't clear, and then by what the reader wants to do: "To let players build a unit, give it a tech level and an owner:"
- The example has to do what the text describes. If the text is about turning something off, show the value that turns it off.
- **Show only the lines it needs.** Readers take every line for a requirement. If it wouldn't work on its own, say so in a comment: `; the rest as for any other team`. If a line replaces a list from the original rules, keep the old entries in it.
- Pick the name of a section by what the block is for:
  - It shows values that work together: a real unit or section, such as `[GAWALL]`, so that readers can compare it with their own file.
  - It only lists settings, or any unit would do: a placeholder, such as `[SOMEWALL]`.
  - It adds something that the original game doesn't have, and the text needs a name for it: a plain word, such as `[AMMOTRUCK]`, marked as `; example vehicle`.
- Comments say what something is, give units or explain their own line: `; Titan`, `; in frames`, or `; higher is slower` if the unit doesn't already show that. What depends on other settings belongs in the text.
- If a line has several fields, say which one to change, so that nobody has to count: "The `1` after `42,0` is the weapon", not "the sixth field".
- If a setting has a fixed set of values, its own page explains all of them, unless `valid_values` already does.
- Put one file name above the block, as in ` ```ini title="rules.ini" `, or `map file` for triggers, teams and everything else that belongs to a mission. Leave out the Firestorm versions (`firestrm.ini`, `artfs.ini`, `aifs.ini`), unless the page is about which files the game loads.

**Mention a unit in the text only when it explains something.** The Mammoth Tank has no business on a page about a limit for all units. If any other unit would do just as well, state the rule without one. The same goes for comparisons: "works like `SuperWeapon`" saves a page of text, but "like the railguns of the Ghost Stalker and the Mammoth Mk. II" saves nothing.

## Formulas and numbers

- Say what a setting does in the game before you show how it is calculated.
- If the reader needs the calculation, one step stays in the sentence. Several steps get a formula in a `text` block, with the names of the keys, the unit of the result, and rounding where it happens:

  ```text
  frames     = Cost × BuildSpeed × 0.9
  per step   = frames / 54, rounded down, at least 1 and at most 255
  build time = per step × 54
  ```

- Calculate an example for the reader only if they would otherwise get a wrong result, because of rounding or a limit that is easy to miss.
- When you calculate something, the reader has to see where each number comes from: a key with its value, the example above, or the formula. If the formula is on another page, don't give a result of it. Say what a higher or lower value does, and link the formula.
- Try a small, a normal and a large value before you write "always", and before you recommend a change.
- **Don't convert times.** How long a frame takes depends on the game speed, so give a time in frames, without seconds. If a setting is in minutes, its unit is "minutes at 15 fps". Say it like that, without a number of frames. Give plain seconds or minutes only for the few things that run on real time, such as the countdown of a dialog.

## Rules and original values

Mods change sides, units, prices and superweapons, and the page still has to be right for them.

- State a rule by its settings: "a superweapon with `Type=DropPod`", not "the GDI superweapon".
- **Leave out everything that is only true because of a value in the original files,** whether you say so or not. The test: would the sentence still be true if `rules.ini` were empty? "Harvesters only collect from cells with the land type `Tiberium`" would. "They can't collect the large crystals" wouldn't, because it depends on the `Land` of these overlays. "Refineries usually do" and "normally the component tower" don't pass either.
- The same goes for advice that only corrects an original value, such as which overlays to change so that green Tiberium explodes.
- To help readers choose a value, say what a higher or lower one does, or give the formula. Don't say what the original units use.
- If names or positions are fixed in the code, such as `E1` and `E2` for drop pods or the 3rd overlay in the list, give them.
- Original units and values are fine in an INI example.

## Headings

Short pages need none. On others, a heading is a label of one to four words that a reader finds while skimming: "Availability", "AI", "Pips", "Unloading", "Charge drain". It isn't a sentence, doesn't start with "What", "How" or "When", and doesn't repeat the subject of the page. Use sentence case, `##` for subjects and `###` for their parts. When you rename a heading, change the links to it.

Use the word a modder would look for, and the topic rather than one case of it: "Rate of fire", not "Firing rate", and "Terrain", not "Rising ground". Don't take a heading or the title of a callout from the current page only because it is there.

## Sentences

- **Say what happens in the plainest words that are correct:** "Lands infantry by drop pod", not "Infantry that lands from orbit". No jokes, metaphors or dramatic openings.
- Short phrases are fine when it is clear what they are about: "Works like `SuperWeapon`." "Only for aircraft that hover." Use the same wording for the same kind of information.
- **Say what the condition is instead of hinting at it:** "a tech level at least as high as its `TechLevel`", not "the right tech level".
- **When you tell the reader to set something, say why, or what goes wrong otherwise,** unless it is obvious: "Give transports a `Size` above the `SizeLimit`, or they can drive into each other with everyone inside." A few words are enough. What simply happens in the game stays a plain statement.
- Say what happens before what doesn't: "It only works on vehicles", not "It doesn't work on infantry, aircraft or buildings". In the same way, say how to do it before what can go wrong.
- Different steps get different words. Noticing a target, choosing it, trying to fire at it and hitting it are not the same.
- Repeat the name of a key or thing when "it", "that" or "one" could mean something else. Never use "it" for two different things in the same sentence: "The listed buildings also need `DockUnload=yes`, or the harvester can't unload there", not "The buildings in it also need `DockUnload=yes`, or it can't unload there".
- Name the thing again or use 's instead of writing "that of" or "those of": "the side's position in `[Sides]`, not the country's position in `[Houses]`". In a list, put the short names first: "`Neutral`, `Special` and the player's house", not "the houses of the player, `Neutral` and `Special`".
- After "all", "everyone" or "nobody", don't add who that includes, unless readers would expect an exception: "all units, even allied ones", but not "all infantry, including engineers".
- Contractions, "if" and "will" are fine wherever you would say them. Too many conditions in a row read like a flowchart: "Units with X do Y" is often shorter.

> **Before:** If the structure cannot be placed there, the vehicle does not deploy. The local player hears the "cannot deploy here" speech for their own vehicle. A computer house's vehicle orders its house's and allies' units off the site, so a later attempt can succeed.
>
> **After:** If there isn't enough room, the vehicle doesn't deploy. The AI then orders its own and allied units out of the way, so that there will be room later.

## Words

- **Use the word that modders know, every time,** even three times in a row: "If the SHP has shadow frames", not "If it has some". Don't describe the thing instead: "reload", not "get its rounds back"; "backwards", not "from the last frame to the first"; "uses the theater palette", not "uses the colors of the terrain". [Word bank](WORDS.md) has the words for each topic.
- **Teach the established terms.** If the original game, map editors or modders have a name for something, use it and explain it where the topic introduces it, even if a plainer word would do: "The persistence of a tag determines how often its trigger can fire", not only "the type of the tag". Readers meet the same word in other tools and forums.
- **For what the game does, say the result,** not the steps of the code. When it chooses between several things, say which one it ends up with in which case: "A harvester normally drives to the nearest free refinery", not "It leaves out refineries that are busy".
- **No words from the code:** "object", "techno", "operational", "eligible", "resolve". Code and data don't "want", "refuse", "hold" or "carry" things.
- **No roles or feelings from outside the game.** Units being repaired are not "patients" on a "visit". Infantry that panics hasn't "calmed down" later: say what the player can see, or how many frames it takes.
- **"Own"** only when it rules something out: "the player's own and allied units".
- **"Leaves the map"** only when something moves over the edge. Otherwise it is destroyed, sold or removed.
- American spelling. INI names and values stay as they are, in backticks.

## Frontmatter, links and Markdown

- The `summary` also appears alone in tables. Say in one short sentence or phrase what the key does, in words that make sense without the page and without backticks, which aren't rendered.
- If several types use the same key, each has its own file, such as `techlevel--aircrafttype.md`, and all of them appear on one page. [Key pages](PAGE-TYPES.md#key-pages) says what the `summary` of each file describes.
- Readers also see `caveats`, `valid_values`, `fields`, `meaning`, the `note` under `when_omitted`, and the `title` and `migration` of change notes. Don't repeat them in the text. Links and backticks work in all of them except the `title`; other Markdown doesn't.
- **Make a link part of a fact.** Say what the reader needs here, and link the word that they may want to look up: "The building needs `Factory=UnitType`", not "`Factory` explains how to make a building a factory". If the only thing to say is that another page exists, put it under `see_also` or `related`.
- Link a key the first time it matters. The sentence has to make sense without following the link. Don't link to the section that comes next.
- Copy addresses that start with `/mapping/` or `/glossary/` from existing pages, because they don't match the file names.
- Write each paragraph of a page or change note as one line. Leave an empty line between a table and the closing `:::` of a box. Don't use HTML or components made for a single page.
- Pages describe the game, not how the manual is made.

## The last check

Read the page as a modder who came to get something done, and stop at every sentence, table cell and INI line:

- **Can it go?** Read on without it. If nothing is missing, delete it. Look twice at what comes after "so", and at a sentence that repeats a rule with numbers.
- **Which one?** Something appears as if the reader already knew it.
- **Where does that number come from?**
- **How would I notice that?** The game doesn't show it.
- **Is that always so?** A condition or the game speed is missing.
- **Didn't you just say the opposite?** A sentence takes back the one before it. If the reason is a bug, delete it. Otherwise, start with the condition.
- **Would a native speaker write it like that?** Reread the sentences that you shortened, since a cut often leaves broken grammar. [WORDS.md](WORDS.md#grammar) lists the usual mistakes.
- **Is that still true in a mod** that replaced [all original units and values](#rules-and-original-values)?
