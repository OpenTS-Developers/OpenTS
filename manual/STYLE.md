# Manual style

This guide is for everything readers see on the OpenTS manual site: the pages
in `content/`, the change notes in `changes/`, the glossary, and the text in
their frontmatter. It replaces [Writing prose](../AGENTS.md#writing-prose) for
them. [Authoring](AUTHORING.md) explains which page a fact belongs on and what
counts as evidence.

The readers are modders who edit INI files and people who make missions. They
know Tiberian Sun well and have never seen its source code. Write for someone
who is new to modding, not for a veteran. A page should read as if an
experienced modder were explaining the setting to another. What counts is what
a reader can understand or do after reading it.

Many pages are older than this guide. Where a page and the guide differ, follow
the guide, and don't take over wording from a page nearby. When you change an
older page, write the part you touch by these rules and leave the rest for its
own rewrite.

## How to work

1. **Find the behavior in the source** under `code/`, including the places that
   call it. An existing page only tells you where to look: it is not evidence,
   and neither are comments, names in the code or other pages. For example, the
   code calls the first drop pod direction "NE", but those pods come from the
   east. The one exception is what a change note says about old behavior, which
   the current source no longer shows. If you can't check something, such as
   what a map editor does, write only what you are sure of.
2. **Make notes before you write.** Most mistakes are not wrong facts but lost
   conditions: a rule gets simplified, and a case where it isn't true goes
   missing. For everything a reader can do or expect, note who or what it works
   for, what has to be true, and what happens.
   - Keep each condition with its result. When two cases end differently, give
     each its own line: regular payments and the one-time bonus, units and
     buildings, the player and the AI, missions and multiplayer.
   - Follow it to what the player sees. A unit can be on the sidebar although
     it can't be ordered. For "the MCV can't crush sandbags", one check that
     refuses something is not enough, because another place may allow it.
   - Go on from there: what happens when it fails, when the setting is missing,
     and later, when something is lost, captured, sold or reset?
   - When the game picks one of several, such as a target or a line in a queue,
     note which ones can be picked, what is compared and which one wins.
3. **Write from your notes, not from an old page.** What is the setting for?
   What would a modder set, what will surprise them, and what goes wrong most
   often? The notes are longer than the page: put in what passes the test under
   [What to keep](#what-to-keep), in the order that helps the reader. If a page
   is short and already clear, edit it instead, and keep every sentence that
   works.
4. **Check the page against your notes, in both directions.**
   - Take every sentence, also in the summary, the tables and the examples, and
     look for a line in your notes that makes it wrong. "An upgrade counts on
     the player's newest building" is wrong, because only buildings that are
     switched on and not being sold are considered. Watch the sentences around
     a correct one as well: "As soon as the player builds something else, it no
     longer counts" makes the same mistake again.
   - Do everything that the page advises, once, in the source: set the key as
     you suggest, and follow what else reads it, in each kind of game that the
     page covers. One page suggested an empty `BaseUnit` for a start without an
     MCV, but in a short game everyone would then lose immediately.
   - Try every general rule on the best-known original units or buildings of
     both sides. "The AI replaces a destroyed defense with a new choice" is
     right for Nod's Laser, but GDI's defenses are upgrades on a tower, and
     that comes back as it was.
   - Take every line of your notes. Is it on the page, is it explained
     elsewhere, or did you leave it out on purpose?
5. **Search `manual/` for links to the page** and read the sentences around
   them. If one promises something, such as "gives the formula", keep that when
   it passes the test. Otherwise change the sentence too.
6. Go through [the last check](#the-last-check).

## What to keep

Keep a detail if the answer to one of these is yes:

- Would a modder write something different in their INI file or map because of
  it?
- Would they run into it with sensible settings and wonder what is wrong?
- Does it crash the game, break saves or cause a desync that someone could
  really run into?

These nearly always pass, and are easily lost when a page gets shorter:

- why a setting seems to do nothing, or a unit doesn't do what it was told
- the unit of a value, such as minutes or cells, and what `0` or a negative
  number means
- formulas and thresholds that people calculate with, including rounding and
  limits when they change the result or explain why a small change does nothing
- what is needed to change something separately, such as the armory without the
  hospital
- on a yes/no key, what happens without it: "Infantry is crushable by default."

Everything else goes, even if it is true and took effort to find: the order of
internal checks, what happens within a single frame, unlikely combinations of
keys, and what other pages already explain (link to those).

For an exception, first decide whether it passes the test. **If it does, name
it:** "if its TeamType has `Droppod=yes` and the team consists only of
infantry". **If it doesn't, leave it out, but keep the sentence true:** make it
narrower, or write "usually" or "normally" instead of "always" or "never".
Don't use these words for something you haven't looked into, or for a condition
that the reader can check.

Leave out reminders to check the spelling of a name, and what a name without a
section does. That is the same for nearly every key and is explained once, in
[Rules registries](content/formats/rules-registries.md). Mention it only where
a wrong name crashes the game. Leave out anything a modder can't see or reach.

## Facts that belong elsewhere

Each fact has one owner, usually the system page about its subject. For every
useful fact that belongs to another page:

- **The reader needs it to use this page**, such as a second key that has to be
  set, or a crash when it isn't: say it here in a sentence, and link to the
  owner for the details.
- **It is explained there:** say it in one short sentence where a reader would
  start to wonder, and link to that section for the rest. The "Entered by..."
  event page says that aircraft docked at a captured building change owner too,
  and links to the capture page for the details.
- **It isn't there:** add it to that page. Don't squeeze it into yours.

When **your page is the owner**, it also explains how the game behaves, not
only what to set. Keep what a player could see in a normal match and wonder
about, such as passengers changing owner with a captured building. Don't leave
it out because experienced modders know it. When it would slow down a reader
who only wants to set things up, move it to a section near the end.

### Other keys

A key page is about its own key. Before you mention another one, ask: **does it
do something different because of the key on this page?** Think of two units,
one with the page's key and one without it. If the other key does the same for
both, leave it out, even when the original unit has it.

- `TiberiumProof` protects a cyborg exactly as it protects any other infantry,
  so the `Cyborg` page doesn't mention it.
- `Fearless` normally keeps infantry from panicking, but a cyborg with it never
  stands up again after losing its legs. Only cyborgs do that, so it belongs on
  the `Cyborg` page.
- `Ammo` normally counts shots. On a hospital it is how many infantry units it
  can heal, so the `Hospital` page explains it.

Keys that have to be set for the page's key to work, or that stop it from
working, belong on the page too.

It also goes the other way: a page doesn't say what else uses a setting it
mentions. The `Hospital` page says that `IRepairRate` sets the time between
healing steps. That armories use it too is for the `IRepairRate` page, which
lists everything useful that the key does. System pages bring related keys
together, so they can cover more, but only what is part of their subject.

## Order

- Readers see the `summary` first, so open with the next thing they need: what
  the setting is for, what happens normally, and what it works on if that isn't
  obvious, such as only aircraft that hover. When a key gives a unit or weapon
  an ability, a familiar one that has it says more than another rule: "like the
  MCV or the Tick Tank". Don't define what every player of the game knows, such
  as what a harvester is. Don't repeat the `summary` in other words.
- Then a short example, then what else the reader can set. Easy parts first:
  many readers stop as soon as they have what they need, so the top of a page
  has to be enough for a basic setup.
- **Whatever a rule needs or excludes stands next to it.** When several
  settings are needed for something to work, name all of them together, in one
  paragraph, list or table. If the details of an exception come later, hint at
  it where the rule stands: "Most teams enter from the map edge. Infantry and
  ships can arrive differently, as described below." Only rare variations go to
  the end.
- **Each section has to work for a reader who comes straight to it** from a
  search or a link. A checklist has to be complete. If another section changes
  the rule, name the condition here and link to it.
- One subject per paragraph, usually two to four sentences that follow from
  each other. Not a row of separate facts.
- Use a list for three or more things the reader picks from or checks, and a
  table to look things up. Otherwise write sentences.
- Use a warning box only for a mistake that a modder is likely to make with a
  normal setup, and that crashes the game, breaks something for good or
  silently fails. Most pages have none, and few need more than one. Use
  `danger` for a crash, a broken save or a desync, and `caution` for everything
  else. Don't use `note` and `tip`. When it only happens to someone who deletes
  what the original rules set, one plain sentence is enough: "Keep the
  animations from the original rules, because the game crashes without them." A
  setting that many mods lose or rename, such as `RepairBay`, still belongs in
  the box.

## Examples

- Show a short INI example early when the page is about something the reader
  sets. **Introduce it by what the reader wants to do:** "To let players build
  a unit, give it a tech level and an owner", not "This is what the original
  rules set for the Titan". Give the general rule before the numbers from the
  example. The text explains the keys and not the unit in the example, so leave
  out remarks such as "as the original cyborgs have".
- One example is normally enough. Add a second one only when the setup is
  really different, such as an explosion that only elite units get. A setup
  that needs two files is one example in two blocks.
- **Use real units, sections and values** from the original game's INI files,
  which are not part of this repository. If any tank, aircraft or building
  would do, take a real one, such as the Titan (`[MMCH]`). Invent a name only
  for something the original game doesn't have, and name it for what it is:
  `[AMMOTRUCK]`, not `[MYAMMOTRUCK]` or `[SomeVehicle]`. Check that the name
  isn't taken, and mark it with a comment such as `; example vehicle`. You can
  add or change lines to show something, such as `SizeLimit=2` on the APC, and
  settings that are new in OpenTS have no original value at all. Check
  comparisons in the text, such as "like the Obelisk of Light", in the same
  files.
- **In the text, name a unit only when the point needs one:** for a formula
  with several steps, to show what an ability looks like, or because the INI
  example right above is about it. A limit in `[General]` that applies to
  everything needs none. "The Mammoth Tank has 600 health, so it will now heal
  to about 450" came out of nowhere on such a page, and everyone can work out
  75% themselves.
- **Show only the lines that the example needs**, even when the original
  section has more. A reader takes every line for a requirement:
  `Factory=UnitType` makes a building produce vehicles, so
  `WeaponsFactory=yes`, which only makes them leave through the door, doesn't
  belong in an example about building units. Another case is `[CYBORG]` with
  `Cyborg=yes` and `Fearless=yes`, without its `TiberiumProof=yes`. Leave out
  sections that are the same as always and link to their page instead. When
  what's left would not work on its own, say so in a comment such as
  `; the rest as for any other team`. When a real unit already has a list in
  the original rules, keep its entries, such as
  `EliteAbilities=SENSORS,EXPLODES` for the Titan, because the new list
  replaces the old one.
- **Comments are for names, units and short values:** `; Titan`, `; in frames`,
  `; the largest Size that can get in`. A rule that the reader has to
  understand, such as "has to share a country with the factory", belongs in the
  text. Leave out comments that say what the line already says.
- **The reader has to be able to change it.** Try one ordinary change yourself:
  another unit, weapon or category. Can the reader tell what else has to
  change, which old entries have to stay, and what will happen? When a line has
  several fields, say which one to change: "The `1` after `42,0` is the
  weapon." Name what the example depends on, such as an aircraft that hovers.
- When a setting has a fixed set of values, explain all of them, in a table if
  there are more than two or three, and use one of them in the example.
- **Name one file above each example**, as in ` ```ini title="rules.ini"
  `: the one where a modder normally sets this, such as `rules.ini`, `art.ini` or `ai.ini`. Use `map
  file` for what belongs to a mission, such as triggers, tags and the teams they send. Don't add the Firestorm versions (`firestrm.ini`, `aifs.ini`, `artfs.ini`)
  or "or map file", because that goes for nearly every setting. Mention another
  file only when the page is about which files the game loads, or when the
  setting works in one of them but not in another.

## Formulas

- First say what the setting does in the game: "More expensive units take
  longer to build." Nobody should have to read the formula to understand the
  setting.
- **Show a formula as a formula**, in a `text` block, when it has several steps
  or settings. Use the key names in it, say what unit the result has, and show
  rounding where it happens. A table of what each key does is a good
  introduction, but doesn't replace the formula.

  ```text
  frames     = Cost × BuildSpeed × 0.9
  per step   = frames / 54, rounded down
  build time = per step × 54
  ```

- Follow it with one worked example that ends with what the player will see:
  "The Titan costs 800. With `BuildSpeed=.8`, that is 576 frames, or 10 per
  step. It takes 540 frames, or 36 seconds at 15 frames per second." Say what
  else changes the result, such as low power, and whose settings count when two
  players are involved. Don't give a result that a later section corrects. Try
  a small, a normal and a large value: the rule may not fit at the ends.
- Keep a single step in the sentence: "Each additional factory multiplies the
  build time by 0.8."

## Rules and original values

Mods can change sides, units, prices and superweapons, and the page still has
to be right for them.

- State the rule by its settings: "a superweapon with `Type=DropPod`", not "the
  GDI superweapon". The original game is welcome as an example that is marked
  as one: "like the MCV", "in the original rules, only GDI has it".
- A rule or warning must not depend on original values: "check that its number
  isn't used in the other file", not "Firestorm uses `23` to `32`". When an
  original value decides what most readers will see, give the rule first and
  then the value: "multiply by 256 to see what one cell costs. At `-10`, the
  default in the original rules, that is 2,560 points".
- Names that are fixed in the code, such as `E1` and `E2` for drop pods, are a
  real limit, so say that they are fixed.
- Don't list what every unit or setting has in the original rules, and don't
  point out where Firestorm differs.
- Say what the reader needs to choose a value, and link to the page of a key
  for the rest. Give the default of another key only when the setup depends on
  it: "Set `Landable=yes` as well. Without it, the player can't select the
  aircraft."
- When leaving a key out does something different from the original rules, say
  so if it would surprise someone: "If `VeteranCap` is missing, nobody will get
  past veteran."
- Before you recommend a change, such as a higher `RepairStep`, calculate it
  with a few different values. If it only helps with some of them, give the
  example and say so.

## Headings

Add headings only when a page has several subjects that readers look for
separately. Most short key pages need none.

A heading is a label, one to four words long, that a reader finds while
skimming. It isn't a sentence, and it doesn't start with "What", "How", "When",
"Where" or "Why". Don't repeat the subject of the page in it. Use the word a
modder would search for: "Availability", "AI", "Pips", "Unloading". When the
section is about one key or feature, that is usually its own name: "Charge
drain" for `UseChargeDrain`.

| Write | Not |
| --- | --- |
| Availability | Becoming available |
| Effects by type | What each behavior delivers |
| Damage (on the Veins page) | Vein damage |

Use `##` for subjects and `###` for their parts. Write headings in sentence
case. When you rename or remove one, find the links to it on other pages and
change them too.

## Sentences

Read each paragraph without the source next to it. It should sound like someone
explaining the setting to a friend who mods: plain, exact, and without effort.

- **Say what the thing does in the plainest words that are correct.** "Lands
  infantry by drop pod", not "Infantry that lands from orbit". Leave out jokes,
  metaphors, dramatic openings and anything that would fit on the back of the
  game's box.
- **An ordinary technical word is better than a chatty paraphrase:** "decides
  what happens next", not "decides how it goes on"; "the result", not "how it
  went".
- **Different steps get different words.** Noticing a target, choosing it,
  firing and hitting are not the same, and neither are trying and succeeding: a
  unit with `Salvo=2` *tries* to fire twice per pass.
- **Name the condition instead of hinting at it.** "The right tech level", "a
  suitable factory" and "a matching owner" leave the reader guessing: "a tech
  level at least as high as its `TechLevel`", "a country in common in `Owner`".
- **Leave out what goes without saying**, such as "This works for any unit, not
  only trucks" when the opening already says what the key works on. The same
  goes for sentences that only announce the next one ("Two things matter
  here.") and short closing sentences that add nothing.
- Say what happens, before what does not. "It only works on vehicles", not "It
  doesn't work on infantry, aircraft or buildings".
- When a sentence introduces a setting, say what it does in terms of the game:
  "`CrateRegen` sets roughly how long a crate stays in one place before it
  respawns somewhere else", not "`CrateRegen` sets the time". Say where a key
  goes when it isn't obvious: on the unit, the weapon, the projectile, the
  warhead or the mission.
- Repeat the name of a key or thing instead of writing "it", "that" or "one"
  when there could be any doubt.
- Use the present tense for how things are, and "will" for what follows from
  something. "If", "will" and contractions are fine wherever you would say
  them: "If there is no room to get out, the passengers will stay on board."
  Several conditions in a row read like a flowchart, so turn some into "Units
  with X do Y" or "Use X to get Y".
- Watch for phrases that come back on every page. Parallel wording is good
  where it helps the reader compare.

> **Before:** Naming a structure lets the vehicle deploy into it. When the
> vehicle is the only object selected, pointing at it shows the deploy cursor,
> or the no-deploy cursor when the vehicle cannot deploy.
>
> **After:** Turns the vehicle into a building when it deploys, like the MCV or
> the Tick Tank.

> **Before:** If the structure cannot be placed there, the vehicle does not
> deploy. The local player hears the "cannot deploy here" speech for their own
> vehicle. A computer house's vehicle orders its house's and allies' units off
> the site, so a later attempt can succeed.
>
> **After:** If there isn't enough room, it stays a vehicle and the player
> hears that it can't deploy there. The AI will also order its own and allied
> units out of the way, so that it can deploy later.

## Words

- **"You"** is the modder or mission maker. The person playing is "the player",
  also on pages about hotkeys. "A player" or "each player" is anyone in the
  match.
- **"Unit"** means vehicles, infantry and aircraft together. Buildings are not
  units: write "units and buildings" for both. Say "vehicle", "infantry" or
  "aircraft" when only that kind is meant, and check in the source which kinds
  the page is really about.
- **"Infantry"**, not "soldier" or "trooper". For a single one use its job,
  such as "the engineer" or "the thief", or "an infantry unit". The plural is
  "infantry": "infantry with `C4=yes`".
- **"Building"**, not "structure". **"AI"**, not "computer" or "computer
  player".
- **"Player"**, not "house", for anything someone does or has in a match. Use
  "house" for triggers, for `[Houses]` in a map, and for campaign sides nobody
  would call a player. "Owner" is fine for a single unit or building.
- **"Health"** for what a unit or building has left. Use `Strength` only for
  the key.
- **Use the words players use.** The reader knows the games, so don't
  paraphrase: "respawn", not "move to a new place"; "get promoted faster", not
  "rise quickly"; "credits", not "money", for amounts; "doesn't stack";
  "immediately" or "instantly", not "at once". Write "allied buildings", not
  "those of their allies", and "regardless of", not "whatever its". Options are
  "enabled" and "disabled". Leave out "therefore".
- **"The original rules"**, not "stock" or "shipped" rules.
- **No role names from outside the game.** Units being repaired, healed,
  promoted or attacked are not "patients", "visitors", "customers", "guests",
  "occupants" or "victims", and what they do is not a "visit". Name the unit
  and what happens: "when the repair stops", "how many infantry units it can
  heal".
- **"Upgrade"**, not "plug", for buildings placed on other buildings.
- **"Service depot"**, not "depot" or "repair depot". When a page is about a
  kind of building, name it and give its key the first time: "service depots
  (`UnitRepair=yes`)", not "buildings with `UnitRepair=yes`" and then suddenly
  "a depot".
- **Avoid words from the code**, such as "object", "techno", "operational",
  "eligible", "admit", "honor" and "resolve". Code and data do not "want",
  "refuse", "hold" or "carry" things. Say what the player sees. If neighboring
  pages use a term that you need, such as "production slot", use the same one
  and explain it the first time.
- **Hidden values:** the game counts things that nobody can see, such as the
  fear of infantry. Don't turn them into a feeling or a picture, such as "once
  they have calmed down". Say what the reader can see or measure: "about 100 to
  255 frames after they are hit".
- **Times:** the game counts frames, and how long a frame lasts depends on the
  game speed. Give the frames. Add seconds only when they help, and always with
  the speed: "450 frames (30 seconds at 15 frames per second)". A minute in
  `rules.ini` is 900 frames, so it is only a real minute at 15 frames per
  second. A skirmish runs at 30 by default. A few things run on real time, such
  as the countdown of a dialog. Check the source, and give those in seconds.
- **INI file names** are lowercase: `rules.ini`, `ai.ini`, `opents.ini`. A file
  that the game itself creates keeps its exact name, such as `spawnSG.ini`.
- **Keys in sentences** are written as `Key`, or as `Key=value` when a value is
  meant, but not as `Key=`.
- **Map areas:** the "playable area" is the part of the map that players can
  see and use (`LocalSize`). The "playfield" is the whole map (`Size`). Check
  in the source which one is meant.
- **"Slot"** needs a word in front of it: a production slot, an upgrade slot, a
  weapon slot.
- **"Leaves the map"** only when something really moves over the edge.
  Otherwise say that it is destroyed, sold or removed.
- **Directions** are those of the map: north is up and to the right on the
  screen. Say so on the page if the reader has to place something by it.
- American spelling. Exact INI names and values stay as they are, in backticks.

## Known bugs

When the game does something wrong, report or fix it. Put it on the page only
when the reader has to work around it, and then say what to do, not what is
broken: "Always set `game_speed`". The rules for boxes are the same as for
other mistakes. The sentence goes when the bug is fixed.

## Frontmatter and links

- Readers see `summary`, `caveats`, `valid_values`, the `fields` of format
  pages, the `meaning` of enum values, the `note` under `when_omitted` and, in
  change notes, `title` and `migration`. Write them by this guide too. The text
  of a page doesn't repeat what these fields and the generated tables already
  say, and it doesn't have to mention every key in a `keys` list.
- **The `summary` also stands alone in tables**, next to the key's name and
  default, where nothing else explains it. Say in one short sentence or phrase
  what the key does or sets, in words that make sense without the page: "When
  the building is captured, the new owner can earn its full
  `ProduceCashBudget`", not "Hands each new owner of a cash-producing structure
  a fresh budget, reviving one that had already spent it". If a key does
  different things in different places, the summary has to fit all of them.
- These tables only use the `summary` of the file without `--` in its name,
  such as `reloadrate.md`. If a key only has pages with `--` in their names, it
  has no description there.
- Link a key the first time it matters. The text has to make sense to someone
  who doesn't click any link: a link adds detail, but never replaces the word
  or half-sentence that explains what is meant. Its text says where it leads.
  Don't link to a section that comes right after. Links within a page are for
  sections further away.
- Copy addresses that start with `/mapping/` or `/glossary/` from existing
  pages, because they don't match file names.

## Markdown

- Write each paragraph of a page or change note as one line, without breaking
  it.
- Leave an empty line between a table and the closing `:::` of a box. Otherwise
  the box stays open.
- Avoid raw HTML, MDX and components made for a single page. Presentation that
  many pages need belongs in the shared Astro components and CSS.
- Pages describe the game, not how the manual is made. Don't call anything on
  them generated, extracted or authored.

## Types of pages

Where these rules differ from the general ones, they win.

### Keys, hotkeys and triggers

- **Key that does nothing:** one or two short sentences: that it does nothing,
  and what to use instead or that it can be left out. No example, no list of
  values, and as the `summary` just "Does nothing." Other pages don't mention
  it, even when it is in their `keys` list. If it only does nothing in some
  places, explain the ones where it works.
- **`caveats` on trigger pages** are already shown as a warning. Use them for
  what everyone who picks this action or event has to know, and don't repeat
  them in the text or in another box.
- **Hotkey command:** say what the player gets from it, then how repeated
  presses behave if that matters.
- **Trigger action or event, team mission:** say what it does in the mission,
  what the parameter means, and what to combine it with. If there are several
  parameters, each one gets its own entry in `valid_values`, in the order of
  the line. When there is something to enter, show a whole line and say which
  field to change. An event without a parameter needs no example. In
  `valid_values`, a house is "the number of a country or a
  `[spawn house](/formats/scenario-objects/#spawn-houses)`", with the link.

### System pages

Start with what the reader can set up or decide, then show a basic working
setup. Each later section starts with its main point.

Long system pages need more preparation, because the same rule often works
differently for different cases:

1. **Before you decide on the sections, list the cases** that you find in the
   source: the player and the AI, missions, skirmish and multiplayer, kinds of
   units and buildings, and settings that change the usual rule.
2. **Follow each normal use from beginning to end:** the unit appears on the
   sidebar, is ordered, paid for, delayed by low power, finished, and leaves
   the factory. What can stop it at each step, and what happens then?
3. **When several cases share most of a rule, compare them before you write the
   common part.** Put the condition that changes the result next to that
   result. A table often shows the differences best.
4. **At the end, read all places that describe the same thing together:** the
   opening, the sections, the tables and the examples. Someone who reads only
   one of them should expect the same result.

### Format pages

- The site shows the `fields` from the frontmatter as a table above the text.
  Give every field a short name that says what it is, such as "Counted type"
  and not "Condition object".
- When a page has no `fields`, put the tables in the text and choose the names
  yourself. Fields that mean something else for every entry get neutral names,
  such as "Extra 1", with a link to the pages that explain them.
- Then use those names everywhere, in the text, the examples and other tables.
  Never make the reader count or search the line: not "the sixth field" or
  "`2`, after another unused `0`, is the side".
- Explain a real line from the original game in one table with a row per field:
  its name, the value in the example, and what to enter there. If the format
  has lines with a different structure, do this for each kind.
- In a table, write what the reader has to enter ("`<none>`", "the unit or
  building", "how many"). Words such as "Used" and "Unused" or "Yes" and "No"
  leave them guessing.
- For values that are hard to put together, such as hexadecimal numbers, first
  give a table of common ones to copy. Then explain step by step how to make
  others, with one example.
- When a map editor writes the format for the reader, recommend it near the
  top: "a map editor such as the [World-Altering
  Editor](https://github.com/CnCNet/WorldAlteringEditor)". Don't recommend
  FinalSun, because it will probably not be updated for OpenTS. Only say what
  the editor can really do. Explaining the format is still useful, but steps
  that few people do by hand go to the end. This is about separate programs.
  Never mention the editor in the game's own code: it is a leftover that nobody
  can open.

A file that consists only of sections and keys, such as `theme.ini`, is
explained like a key page: a small working example first, then the settings a
modder needs to get started. Names that the game looks for in the file belong
on the page too.

A number that is a position in a list, such as `[BuildingTypes]`, is explained
where the reader has to enter it: that it is counted from `0`, that the labels
in front of the entries don't matter, and that new entries belong at the end of
the list.

### Change notes

The release notes list only the titles. The text has a page of its own.
[Lifecycle records](AUTHORING.md#lifecycle-records) explains when a change
needs a note and what goes into its fields.

- **Title:** says what a reader can do now or which problem is gone, and makes
  sense on its own in a long list. "The AI can now build shipyards", "Sensor
  arrays no longer work while disabled". Fixes start with "Fix" and name the
  bug the player saw, but use "Fix" only when mods need no change. Otherwise
  say what is different now. "Add" and "Allow" are fine for new features when
  they make the title clearer. Keep it short, and leave out backticks, because
  they are not rendered.
- **Text:** the old behavior, the new behavior and what to change in a mod,
  usually in one to three short paragraphs. Start with whichever makes the
  change easiest to understand. For a new setting, that is often the setting
  and a short example, but a note doesn't need one: the page of the setting has
  it. When a note covers several things, give each its own paragraph with its
  exceptions.
- Don't repeat the title, describe the code, or tell how the change was
  developed. Name what the reader will see or has to do, not the routine that
  caused the bug. Leave out what stays the same, unless a reader would expect
  it to change.
- A credit line doesn't count as one of the paragraphs. Write one only when the
  names in `credit` don't make clear who did what.
- Put what existing mods or maps have to change into `migration`. If the change
  isn't a breaking one, so that the note can't have that field, say it in the
  text.
- When a note is for people who write a client or a tool, keep every fact and
  all file, field and option names.
- Link the page that explains the feature, and terms or trigger actions that a
  reader has to look up.

> **Before:** Lose a sensor array's coverage while it is out of service
>
> **After:** Sensor arrays no longer work while disabled
>
> Buildings with `SensorArray=yes` used to keep sensing cloaked units while
> they were switched off, stunned by an EM pulse or out of power. Now they
> stop, and start again once they are back in service.

### Specification pages

Some pages are technical documentation, read by people who write a client, a
launcher or a tool that has to work with OpenTS. They build their program from
the page, so a missing detail becomes a bug in it. These are:

- `formats/`: `launch-request`, `spawn-ini`, `capture-ini`, `stats-dmp`,
  `save-games`, `mix`, `shp`, `vxl-hva`, `aud`, `vqa` and `scenario-terrain`
- everything in `internals/`, which is for people who work on the engine and
  may assume that they know C++ and the repository

If another page is clearly written for programmers too, treat it the same way.
The rules for sentences, words, headings and format pages still apply, with
these differences:

- **Don't cut facts.** The test under [What to keep](#what-to-keep) doesn't
  apply. Keep every field, type, size, order, default, limit, error and exit
  code, and what happens with a missing or wrong value. Drop only repetition,
  wrong statements and code details that no other program can notice.
- **Add what is missing** when a program needs it, such as what an absent field
  means. Keep every documented case, including input that is rejected.
- **One owner per fact here too:** when another specification or a schema file
  in the repository has the details, such as field numbers or the meaning of an
  option, link to it. Types, limits and defaults of this format stay on the
  page.
- **Be exact.** Write "must", "always" and "never" where they are true. Don't
  round, simplify or write "usually" without saying what the exceptions are.
- **Technical terms are fine** where the reader needs them: byte offsets,
  "little-endian", "UTF-8", "CRC". Explain only what is special to this game.
- **Avoid "you" and "your".** Name the programs by what they do: "the launcher
  writes the file, and the game deletes it", not "your launcher". For something
  the programmer has to do, a plain instruction is enough: "Always check the
  result file."
- **Order**, as far as it fits the page: what the file is for and who writes
  and reads it, then the steps that the other program has to take, if there are
  several, then a complete example that works (for a binary file, a readable
  form and the command that turns it into the file), with the output as well as
  the input, then the reference in tables, then errors and versions.

## The last check

You have already checked the facts against your notes. Now read the page as a
reader.

1. Read the page from top to bottom as a modder who came to get something done.
   What can they do now? If a passage didn't get better, go back to the old
   wording.
2. Stop at every sentence, table cell and INI line, and ask what a reader would
   ask:
   - **Which one?** "A vehicle that leaves a depot", when no depot was
     mentioned before.
   - **How would I notice that?** "Once they have calmed down", when the game
     doesn't show it.
   - **Is that always so?** "A little over 5 seconds", when it depends on the
     game speed.
   - **Why are you telling me this?** The Mammoth Tank on a page about a
     general limit, or an INI line that the example works without.
   - **Isn't that obvious?** "This works for any unit, not only trucks."
3. Read each section as if you came straight to it. Is a condition missing that
   stands somewhere else on the page?
4. Change one thing in each example, and calculate every number again.
5. Imagine a mod that replaced all original units and values. Is every rule
   still true?
