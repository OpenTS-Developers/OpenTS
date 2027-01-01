# Word bank

The words and phrases that modders use, for writers of the manual. They come from the docs of Ares, Phobos and Vinifera and from corrections of earlier pages. [Style](STYLE.md) has the rules for sentences.

- Look here before you describe something in your own words.
- The phrases show what sounds normal. Don't build sentences out of them, and don't use one that isn't exactly true for your case.
- Read "All pages" and the categories that your topic belongs to.
- A word that is missing here isn't forbidden. If you had to look for a better one, add it.

## All pages

| Write | Meaning, and what not to write |
| --- | --- |
| you | The modder or mission maker. The person playing is "the player". |
| unit | Vehicles, infantry and aircraft, but not buildings: "units and buildings". Say "vehicle" when only vehicles are meant. |
| infantry | Not "soldier" or "trooper". A single one is "the engineer" or "an infantry unit". |
| building | Not "structure". |
| AI | Not "computer" or "computer player". |
| player | Not "house", except for triggers, `[Houses]` in a map, and campaign sides that nobody would call a player. |
| health | What a unit or building has now. `Strength` is the key for the maximum. |
| frame | One picture of an SHP file or animation, not "image". It is also the unit of time: if both appear close together, write "game frame" for the time. |
| SHP, voxel | "An SHP vehicle", "a voxel turret". Not "shape" or "drawn from shapes". |
| the original rules, original units | What came with the game. Not "stock" or "shipped". |
| upgrade | A building with `PowersUpBuilding`, placed on another building. Not "plug" or "add-on". |
| service depot | Not "depot", "repair depot", "repair bay" or "pad". |
| production slot, upgrade slot, weapon slot | Not "slot" alone. |
| playable area | The part of the map that players can use (`LocalSize`). The whole map (`Size`) is the "playfield". |
| credits, respawn, get promoted, doesn't stack, immediately, enabled, disabled | The words that players use, not a paraphrase. |
| `Key`, `Key=value` | Not `Key=`. |
| switches to the `Guard` mission | Not "stands guard". Call missions by the names that they have in map files. |
| is used, is ignored, is the maximum | Say what happens to a value: "If a setting appears twice, the later value is used". Not "the later value counts" or "counts as written". |
| set, choose, enter | "Set a particle system", "the particle in `HoldsWhat`". "Set this weapon as `Secondary`". Not "name a particle system", "the particle that it names" or "put the weapon into `Secondary`". |
| `rules.ini`, `ai.ini` | Lowercase, except for files that the game itself creates, such as `SVGM_000.NET`. |
| pathfinding | "The pathfinding looks for a way". For `MovementZone`. `SpeedType` determines what terrain a unit can enter and how fast it moves there. |
| resetting key | A setting that goes back to its default if a later file has the section without it. "This is a resetting key. Repeat it in every rules file or map that has the section of the particle, or it is reset to ...", with a link to `/formats/ini-syntax/#resetting-keys`. |
| is read from | "The animation is read from the section of the image." Settings don't "go into" or "belong in" a section. |
| type | "The list for its type", "all types of Tiberium". Not "kind". |
| determines, sets | "The warhead determines how much damage each armor type takes." Settings and files don't "decide". |
| has no effect | Not "makes no difference". |
| regardless of | Not "whatever the ...", "no matter how" or "however many". |
| is added to | Not "comes on top of". |
| calculated from, depends on | Not "follows from". |
| even, including | "Even in multiplayer", "all players, including allies". Not "also in multiplayer" or "all players, also allies", which is German. "Also" only adds another fact: "It also turns on `Splits`". |
| automatically | Not "on its own". |
| removes | "`none` removes the weapon". Not "takes away". |
| a random sound, at random | Not "chooses one and keeps it": things don't choose. |
| rejects, rejected | "The game rejects the request." For requests, commands, packets and values. Not "refuses". |
| case-sensitive | Not "upper and lower case matter". |
| friendly units, enemy units | Not "friends". |
| stops attacking, abandons the target | Not "gives up the target". |
| damaged, at yellow health or below | Not "weak" or "hurt". |
| destroyed, self-destructs | Not "destroys itself". |
| or the game crashes | "Every weapon that is fired needs a projectile, or the game crashes." Not "crashes at the latest when". |

## Grammar

These mistakes came up again and again in finished pages:

| Write | Not |
| --- | --- |
| a value other than `0`, a different country than | another value than `0`, another country than |
| repairs its own and allied buildings, a building of its owner or an ally | repairs own and allied buildings, an own building |
| The volume only counts if the numbers are equal. | Only if the numbers are equal, the volume counts. |
| the first and third numbers, the 4th to 6th tiles | the first and third number, the 4th to 6th tile |
| have had it since | have it since |
| no ships or aircraft, doesn't work for ships or aircraft | no ships and aircraft, doesn't work for ships and aircraft |
| It has no effect on ships. Only aircraft use it. | It has no effect on ships, only aircraft use it. |
| as long as they have the prerequisites | as far as they have the prerequisites |
| even in multiplayer (a surprising case) | also in multiplayer |
| as a percentage of the highest amount | in percent of the player with the highest amount |
| the timer restarts | the time starts again |
| the minimum `IQ` at which the AI does this | the `IQ` from which the AI does this |
| after the player wins a mission | after a won mission |
| the cells that were revealed before this action | the cells that were revealed before |
| with neither `Turret=yes` nor `FiringFrames` | without `Turret=yes` and `FiringFrames` |
| the player's and allied units | the units of the player and those of allies |
| the time between two shots | the time that is between two shots |
| preferably the same as | best the same as |
| an infantry unit, infantry appears | an infantry, infantries appear |
| deals 50 damage | has a damage of 50 |
| text, a line of text | a text |
| anymore, afterward, gray, acknowledgment | any more, afterwards, grey, acknowledgement |

## Weapons

| Write | Meaning, and what not to write |
| --- | --- |
| primary weapon, secondary weapon | The weapon set as `Primary` or `Secondary`. Not "first weapon", "second weapon" or "the weapon in `Primary`". |
| ammo, round | "Limited ammo", "one round per shot". Not "ammunition". |
| reloads | "Reloads one round every 450 frames", "never reloads". Not "gets rounds back", "fills up" or "its `ROF` is over". |
| delay | The time between the shots of a burst. Not "pause". |
| burst | "Fires several shots before it has to reload". Not "in quick succession". |
| alternates between two barrels | Not "from each barrel in turn" or "from the other side". |
| in range, out of range | "When its target is in range". |
| a longer range, the actual range | "The actual range is a third of a cell shorter". Not "reaches farther" or "reaches a third of a cell less". |
| minimum range | Not "how close a target can be". |
| damage percentage | What `Verses` gives for an armor type. Not "does a higher percentage". |
| explosion radius, damage radius | Not "how far the explosion reaches". |
| firing position | Where the shots start (`PrimaryFireFLH`). Not "the point from which it fires" after the first time. |
| muzzle flash | Only for that use of `Anim`. In general, it is the animation of the weapon. |
| homing, arcing, invisible projectile | Not "nothing is seen flying". |
| accelerates | Not "gets faster". |
| charges, charge time | "The charge time is added to the `ROF`." |
| fires on a frame, plays backwards | For animations. Not "a moment of the animation" or "from the last frame to the first". |
| pivot | Of a barrel. Not "the point around which it moves". |
| panics, fear | Infantry with `Fraidycat=yes` panics. For others, name their fear. Not "is frightened". |

## Projectiles

| Write | Meaning, and what not to write |
| --- | --- |
| projectile | What flies, and its section. Not "bullet", "round" or "missile" in general. A "shot" is one firing of the weapon. |
| homing projectile, homes in on | With `ROT` above `0`. Not "steered", "guided" or "chases". |
| turns more sharply | What a higher `ROT` does. |
| arcing projectile, high arc | With `Arcing=yes`. Not "lobbed". |
| hits, misses, explodes | Not "detonates", "impacts" or "ends its flight". |
| inaccurate, scatter distance | "Lands up to 1 cell away from the target". Not "strays" or "drifts off". |
| splits into | "Splits into 10 projectiles". Not "breaks up" or "releases". |
| flies over walls, flies past | Not "clears" or "passes above". |
| bounces | Not "ricochets" or "skips". |
| torpedo | A projectile with `Level=yes`. |
| submerged | Units under water. |
| trail | "Leaves a trail of smoke". The animation is the `Trailer`. |

## Warheads

| Write | Meaning, and what not to write |
| --- | --- |
| does damage, damages | "The weapon does 50% damage to infantry". Not "inflicts" or "strikes for". |
| damage radius, full damage | Not "blast radius" or "area of effect". At the center of the explosion there is full damage. |
| Verses | The percentages for each armor type. "Has 50% `Verses` against `heavy`". |
| hits, explodes at | "When the warhead hits". Not "delivers", "applies" or "goes off". |
| lying down | Of infantry, for `ProneDamage`. "Prone" is fine too. |
| rocks | Vehicles tilt back and forth. Not "sways" or "shakes". |
| web, caught in a web | Not "webbed" in running text, or "entangled". |
| crater | The hole or mark in the ground. "Deforms the ground" changes its height. |
| splash | The animation on water. Not "splash damage". |

## Beam and flame weapons

| Write | Meaning, and what not to write |
| --- | --- |
| laser, laser beam | Not "ray" or "light beam". |
| railgun | A weapon with `IsRailgun=yes`. Its beam damages everything in its path. |
| sonic weapon, sonic wave | A weapon with `IsSonic=yes`. |
| flamethrower, fire weapon | A weapon with `UseFireParticles=yes`. |
| is visible for 15 frames, fades out | Of a laser. Not "lives" or "persists". |
| particle system, particles | As in their sections. Not "effect" or "emitter". |

## Tiberium

| Write | Meaning, and what not to write |
| --- | --- |
| Tiberium, Tiberium field | Not "ore", "patch" or "crystals". |
| Tiberium type | A section from `[Tiberiums]`. |
| grows, spreads | More Tiberium in the same cell, and new Tiberium in cells next to it. Not "matures", "expands" or "seeds". |
| Tiberium tree | A terrain object with `SpawnsTiberium=yes`. |
| Tiberian Fiend | The animal with the ID `DOGGIE`. For the setting, say "infantry with `Doggie=yes`". Not "dog", which is a real one, like the attack dogs in Red Alert 2. |
| visceroid | What infantry can turn into when Tiberium kills them. |
| chain reaction, explodes | Of Tiberium. Not "ignites" or "cooks off". |
| is worth 25 credits | Not "yields" or "is valued at". |

## Overused words

Earlier pages use these words up to 60 times as often as the docs of other mods. They are fine in their plain sense, "the harvester carries Tiberium" or "the player keeps the credits". Replace them when they stand in for what really happens.

| Overused | Instead |
| --- | --- |
| holds, carries | "The section contains the settings", "the unit has a weapon". |
| nothing happens, nothing is drawn | Say what the player gets: "the building doesn't fire", "the animation is invisible". |
| describes | "The manual has all INI settings", "the file contains the settings of a match", "the page is about". |
| covers | "Applies to all vehicles", "is about", or the size in cells. |
| keeps, stays | "Uses the default", not "keeps its default". "Doesn't move", not "stays where it is". Drop the sentence if nobody expects a change. |
| leaves | "Don't set a `Burst`", not "leave `Burst` at `1`". "Is skipped", not "is left out". A unit can leave a war factory. |
| reads, takes, gives | "The game uses the first value", "set two numbers". The game reads files, but a setting doesn't read anything. |
| reaches | "Is in range", "arrives at". |
| still | Only if the reader expects that something has ended. |
| of its own, at all, in turn, exactly | Usually the sentence says the same without it. |
| such a unit, an ordinary unit | Name it: "a unit with `Cloakable=yes`", "any other unit". |
| therefore | "So", or start a new sentence. |

## Units and movement

| Write | Meaning, and what not to write |
| --- | --- |
| deploys, undeploys | Not "unpacks" or "packs up". |
| passengers, enters, unloads | "Infantry enters the APC", "the APC unloads". Not "cargo", "boards" or "lets out". |
| survivors | The infantry that comes out of a destroyed or sold building or vehicle. Not "escapees". |
| ejected | Passengers or survivors that come out without an order. |
| crushes | Not "runs over" or "flattens". |
| scatters | Moves out of the way automatically. Not "steps aside". |
| move order, attack order | What a player gives. Not "is sent" or "is told to go". |
| stands still | Not "is stationary" or "is at rest". |
| in the air, on the ground | Not "airborne" or "aloft". |
| landing pad | Any building where aircraft reload. "Helipad" is only the GDI and Nod building. |
| docks | For harvesters and aircraft at their building. Not "visits". |
| harvester, Tiberium | Not "miner" or "ore". |
| harvests or collects, unloads | "Harvesting and unloading speed", "harvesters collect one unit at a time". Not "loads Tiberium". |
| subterranean | Units that dig. Not "underground units". |
| cloaks, uncloaks, cloaked | Not "becomes invisible", "stealthed" or "reveals itself". |
| cell, lepton | Not "tile" or "square". |
| slope, cliff | A cliff can't be crossed. |
| passable, impassable | "Water is impassable for tanks". Not "refuses the unit" or "admits". |
| locomotor | How a unit moves: "with the hover locomotor". Not "movement system" or "drive". |
| jumpjet, hover unit, ship | Not "flying infantry", "hovercraft" in general, or "vessel". |
| digs in, surfaces | Of subterranean units. Not "submerges" or "emerges". |
| turns, turn rate | Not "rotates" or "swings around". |
| carryall | Picks up and drops off vehicles. Not "lifts" or "sets down its load". |
| paradrops, lands by parachute | Not "drops in". |
| strafes, strafing run | An aircraft that fires while flying over the target. Not "pass". |
| hovers | An aircraft that fires while hovering in place. |
| engineer, thief, spy | Infantry with `Engineer`, `VehicleThief` or `Agent`. |
| plants C4 | Not "arms the structure" or "places a charge". |
| steals a vehicle | Not "takes over" or "commandeers". |
| disguised | "Looks like enemy infantry to other players". Not "masked". |

## Buildings and production

| Write | Meaning, and what not to write |
| --- | --- |
| build time, build speed | Not "production time" or "how long it takes to make". |
| prerequisite | Not "requirement". |
| owners | The countries in `Owner`: "set its owners", heading "Owners". Not "its countries". A "country" is the country itself, such as GDI, or the one that a player has chosen. |
| build queue, queued | Not "waiting list" or "lined up". |
| places a building | The player does that when it is finished. Not "puts down". |
| buildup | The animation that plays when a building is placed and plays backwards when it is sold. "Plays its buildup", "during the buildup". Not "goes up". |
| foundation | The cells that a building covers. Not "footprint". Give its size as the value, such as `3x2`. Not "two cells deep". |
| Construction Yard, war factory, barracks | Use the names from the game, not "factory for vehicles". |
| rally point | Not "gathering point". |
| low power | Not "power shortage" or "insufficient power". |
| produces power, uses power | Not "consumes", "supplies" or "generates". |
| switched off | By its owner, with the power button. Not "offline" or "powered down". |
| sells, refund | "The refund is half of the cost". Not "gets its money back". |
| captures, infiltrates | "Captures" if the owner changes. |
| repairs | "Heals" is for infantry. |
| base defense | Not "defensive structure". |
| superweapon | One word. |
| cost | Not "price". |
| factory | A building with `Factory`. For a certain one, its name from the game. |
| hospital, armory | Infantry "enters" them. Not "visits" or "patients". |
| build area, adjacency | The build area is made up of the cells close enough to the base for a new building. Adjacency is the rule behind it. Introduce the word where the page explains it. |
| wall, wall section | One cell of a wall is a section. |
| gate opens, closes | Not "raises" or "lowers". |
| laser fence, fence post | The posts are buildings. The fence between them is switched on. |

## Combat and damage

| Write | Meaning, and what not to write |
| --- | --- |
| armor type | Not "armor class" or "kind of armor". |
| immune to | Not "unaffected by" or "can't be harmed". |
| yellow health, red health | The states of the health bar. Add the setting if the reader can change it. |
| retaliates | Attacks whoever attacked it. Not "answers fire" or "defends itself". |
| target, chooses a target | Not "victim". "Looks for targets" is the search before it. |
| attacks, fires at, hits, destroys | Four different things. "Kills" is for infantry. |
| green, regular, veteran, elite, rank | "Gets promoted", "at elite rank". Not "levels up", and not "rookie". |
| experience | What a unit collects for a promotion. |
| allied, enemy | Not "friendly houses" or "hostile". |
| damage radius | How far from the explosion there is still damage. |
| EMP | "Disabled by an EMP". Not "paralyzed" or "stunned". |
| heals itself | Not "regenerates". |
| explodes, explosion | Not "detonates", except in names. |

## Superweapons

| Write | Meaning, and what not to write |
| --- | --- |
| charges, is ready | "The superweapon charges and is then ready." |
| gives, provides | "A building with `SuperWeapon` gives it to its owner." Not "grants" or "delivers". |
| uses, fires, launches | Players use a superweapon. Weapons are fired, missiles launched. |
| activate, turn off | For superweapons with `UseChargeDrain`, such as the firestorm defense. Call them charge-drain superweapons. |
| target | Not "aim point" or "impact point". |
| missile silo | The building that launches the missile. |
| hunter-seeker | With a hyphen. Not "drone". A "limpet drone" is a different unit. |
| drop pod | Two words. A drop pod "lands". |
| firestorm defense, firestorm wall | The superweapon, and the walls that it activates. |
| ion storm, lightning | The storm "starts" and "ends". Lightning "strikes" or "hits". |

## Artwork and animations

| Write | Meaning, and what not to write |
| --- | --- |
| cameo | The picture in the sidebar. Not "icon". |
| column | "The left column of the sidebar". Not "strip". |
| animation | "Anim" only in names. |
| plays, loops | "The animation plays once", "it loops". Not "runs" or "repeats itself". |
| facing | One of the directions that an SHP or voxel is drawn in: "8 facings". Otherwise "direction". |
| palette | Not "color table" or "the colors of ...". |
| largest frame | Of an animation, for craters, scorch marks and fires: the frame with the highest width × height in pixels, without its transparent border. Not "largest picture" or "largest artwork". |
| theater palette | The palette of the ground, such as `ISOTEM.PAL`. Not "the colors of the terrain". |
| unit palette | Such as `UNITTEM.PAL`. Not "the palette of units". |
| remap, remap colors | The colors in artwork that are replaced by the owner's color: "with the owner's remap", "without remap", "remapped to the owner's color". Not "house color". |
| shadow, translucent | "50% translucent". Not "see-through". |
| theater | Not "climate" or "tileset". |
| drawn above, drawn behind | Not "covers", which also has another meaning. |
| turret, barrel | Not "gun". |
| model | Only for voxels. An SHP file has frames. |
| loose file | A file in the game folder, not in a MIX archive. |

## Sound and interface

| Write | Meaning, and what not to write |
| --- | --- |
| EVA | "EVA says ...". Not "the announcer" or "a speech". |
| voice | What a unit says. |
| sound, music, track | "Track" for one piece of music. Not "theme", except in names. |
| sidebar, tab | Not "build menu" or "strip". |
| tooltip | Not "hint" or "popup". |
| hotkey | Not "keyboard command", "key binding" or "shortcut". |
| cursor, mouse pointer | "Cursor" for the shape that the game shows. |
| radar | Not "minimap". |
| pips | The small marks below a selected unit. |
| selection box, selection brackets | The box that the player drags with the mouse, and the marks around a selected unit or building. |
| health bar | Not "strength bar". |
| message | Text at the top of the screen. |
| action line | The line from a unit to its target or destination. |

## Maps and missions

| Write | Meaning, and what not to write |
| --- | --- |
| mission, map | "Mission" in the campaign, "map" for everything else and for the file. Not "scenario". |
| skirmish, campaign | Not "single player" if only one of them is meant. |
| the trigger fires | Its events have happened, and its actions are executed. Not "springs", "runs its actions" or "is activated". |
| team, TeamType | "Team" for the units on the map, `TeamType` for its section. |
| script, TaskForce | What the team does, and which units it has. |
| waypoint, cell tag | Not "marker". |
| difficulty level | Not "handicap". |
| reinforcements | Units that a trigger brings in. |
| shroud, fog of war | Shroud covers terrain the player has never explored. Fog of war covers explored terrain the player can no longer see. |
| reveals | "Reveals the map". Not "uncovers" or "lifts the shroud". |
| crate | Not "goodie" or "bonus box". |
| edge of the map | Not "border". |
| north | Up and to the right on the screen. |

## Triggers, crates and radar

| Write | Meaning, and what not to write |
| --- | --- |
| trigger, event, action | The event of a trigger happens, and then the trigger fires and its actions are executed. A team executes the missions of its script. Not "carries out" for either; units carry out orders. Not "springs", and not "condition" or "effect" for the parts. |
| tag | Connects a trigger with a unit, building or cell. "A unit with the tag". Not "carries a tag". |
| cell tag | A tag on a cell of the map. |
| persistence of a tag: volatile (`0`), semi-persistent (`1`), persistent (`2`) | How often its trigger can fire. "With a persistent tag (`2`)". Not "tag type". Link to the section Persistence of the Triggers page the first time. |
| stays true | An event that is remembered, so that the other events can come later. |
| map name, briefing | What the player reads about a mission. |
| house | A house of the map, with its own money and units. A country is something else. |
| carry-over | Money that comes from the previous mission. "Takes part of the money into the next mission". |
| movie | Not "cutscene" or "video". |
| playable area | The part of the map inside `LocalSize`. The first time, link to the setting. |
| crate, what the crate gives | "The crate gives money." Not "powerup", "goodie" or "bonus", except in the names of settings. |
| picks up a crate | Not "collects", "claims" or "triggers". |
| radar map | The small map in the sidebar. Not "minimap". |
| radar event | The rectangle that shrinks around a place on the radar map. |
| veins, veinhole, veinhole monster | The plants, the hole that they grow from, and its monster. Not "weeds", except in the names of settings. |
| fully grown veins, thin veins | Veins that damage units, and veins that are still growing. Not "mature". |
| vein harvester | A vehicle with `Weeder=yes`. |
| random map, map generator | Not "seed map" or "RMG", except in the names of settings. |

## Terrain and theaters

| Write | Meaning, and what not to write |
| --- | --- |
| theater | Temperate, snow, or a new one. Not "climate" or "biome". |
| tile, tile set | One image of the ground, and a `[TileSet…]` section with several of them. Not "tileset role". |
| terrain | The ground of the map. |
| terrain object | A tree, rock or the like from `[TerrainTypes]`. |
| overlay | An entry in `[OverlayTypes]`: walls, Tiberium, crates, barrels, tracks. |
| smudge | A scorch mark or crater from `[SmudgeTypes]`. |
| land type | Clear, road, rough and so on. It determines who can pass. |
| height level | One step up on the map. Not "elevation step". |
| slope, cliff | Not "ramp" for the ground, except in the names of settings. |
| bridge, bridge repair hut | An engineer repairs the bridge from its hut. Not "span" or "deck", unless it's about the part that units drive on. |
| ice breaks, ice cracks, ice grows back | Not "fails" or "refreezes". |
| lighting, ambient light | The brightness and color of the map. Not "illumination". |
| light source, spotlight | A building that lights up its surroundings, and a moving light of a building. |

## AI and countries

| Write | Meaning, and what not to write |
| --- | --- |
| the AI | "The AI builds", "the AI's base". Not "computer house", "the computer" or "the AI player". |
| country, side | `[GDI]` and `[Nod]` in `[Houses]` of `rules.ini` are countries. A side in `[Sides]` groups countries. Not "house" for them. |
| base plan | The list of buildings that the AI builds in order. Its entries are "base nodes". Not "build list". |
| base defense | A building that defends the base. Not "defensive structure". |
| AI trigger | An entry in `[AITriggerTypes]`. The AI "chooses" one at random, and its "weight" makes it more or less likely. Not "draws", "suggests" or "pass". |
| builds a team | The AI trains and builds the units of a team, or uses units that it already has. Not "team production" or "demand". |
| recruits | A team takes existing units that aren't busy. |
| the team is complete, incomplete | All units of its TaskForce are there, or some are missing. Not "at strength" or "filled". |
| gathers | The members of a team come together. Not "regroups" or "coalesces". |
| disbands | The team no longer exists, but its units do. |
| the script, its missions | One line of a script is a mission: "The team attacks, then goes on with the next mission." |
| the enemy of the AI | The player or house that the AI attacks at the moment. Not "declared enemy". |
| anger | What the AI feels toward somebody who attacks it. The one it is angriest at becomes its enemy. |
| threat | How dangerous units and buildings are for the AI, from `ThreatPosed`. |
| hard, normal, easy AI | "The hard AI". Not "difficulty slot". |

## Multiplayer

| Write | Meaning, and what not to write |
| --- | --- |
| match | One multiplayer or skirmish game. |
| observer | Not "spectator". |
| host | The player who opened the game. |
| ally, alliance, allied | "If the alliance is mutual". |
| is defeated | Not "loses" or "dies". |
| goes out of sync | Not "desyncs". |
| delay, lag | "Delay" for what a setting changes. "Lag" for what players notice. |
| connection | "Loses the connection". Not "drops out". |
| starting position | Not "spawn point" or "start location". |
| game speed | Not "frame rate" or "tempo". |
| saved game | Not "savegame" or "save file". |

## File formats

| Write | Meaning, and what not to write |
| --- | --- |
| offset | Not "the byte where it starts". |
| padded, padding | Not "filled up". |
| append | Not "put after". |
| big-endian, little-endian | Not "highest byte first". |
| empty archive, file count | Not "an archive without files". |
| is treated as missing | Not "counts as missing". |
