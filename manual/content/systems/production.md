---
title: Production and factories
summary: "How houses order, build, pay for and release objects, and which rules limit what they can build."
category: buildings-economy
keys:
  - AIParallelProduction
  - AltToRally
  - Armory
  - BuildLimit
  - BuildSpeed
  - BuildTime
  - BuildupTime
  - ConstructionYard
  - Cost
  - DoubleOwned
  - Factory
  - FactoryCategories
  - FreeUnit
  - GameSpeedBias
  - Gate
  - GateStages
  - Hospital
  - MaximumQueuedObjects
  - MinProductionSpeed
  - MultipleFactory
  - MultipleFactoryCap
  - Naval
  - Owner
  - PadAircraft
  - PlacementDelay
  - Prerequisite
  - PrerequisiteBarracks
  - PrerequisiteFactory
  - PrerequisiteGDIFactory
  - PrerequisiteNodFactory
  - PrerequisitePower
  - PrerequisiteRadar
  - PrerequisiteTech
  - ProductionCategory
  - ScoldSound
  - SeparateAircraft
  - TechLevel
  - UnitRepair
  - Wall
  - WallBuildSpeedCoefficient
  - WeaponsFactory
related:
  - type: system
    id: ai-base-building
  - type: system
    id: power
---

Players and computer houses produce objects in two different ways.

A player's house has a production slot for each kind of object: one each for infantry, vehicles, aircraft and structures. Rules can add a slot for naval vehicles and one for defenses, as [Production categories](#production-categories) describes. Each slot builds one object at a time, with a queue behind it, however many factories the house owns. Six war factories do not build six vehicles at once. They only change how long the one vehicle in the slot takes, as [More than one factory](#more-than-one-factory) explains.

A computer house shares a production slot between its factories only when [`AISharedQueues`](/keys/aisharedqueues/) lists the slot. Otherwise each of its factory structures builds an object of its own, so six war factories build six vehicles at a time. Every idle factory takes the type its house currently wants for that production slot, so factories that start together build the same type. The house chooses again each time an object of that slot leaves a factory. See [Computer production](#computer-production).

In both cases an object takes 54 production steps, and part of its price is charged as the steps advance. The finished object then waits out of play until a factory lets it out.

## What counts as a factory

A BuildingType is a factory when its [`Factory=`](/keys/factory/) names the kind of object it produces.

```ini title="rules.ini"
[MYWEAP] ; example war factory BuildingType
Factory=UnitType
WeaponsFactory=yes
Owner=GDI,Nod
```

When a player orders an object, the house looks for a structure that passes all of these tests, in this order:

- it is on the map;
- it is owned by this house;
- its [`Factory=`](/keys/factory/) names the kind of object being ordered;
- it builds the order's [production category](#production-categories);
- it is switched on;
- it is neither being sold nor queued to be sold;
- the product has not reached its [build limit](#build-limits);
- the factory type's [`Owner=`](/keys/owner/) shares at least one country with the product's `Owner=`;
- **Any of:**
  - the factory's type is not listed in [`BuildConst`](/keys/buildconst/);
  - [`MultiMCV=yes`](/keys/multimcv/) is set;
  - the structure acts for a country that is one of the product's owners.

A structure keeps the country it acts for when it changes hands, so the last test lets a captured construction yard keep building its original owner's structures.

The search takes the first passing structure that is the [primary factory](#the-primary-factory) of the object's category. Without one, it takes the last passing structure. For an aircraft, a pad already in radio contact with an aircraft, such as one parked on it, is used only when no free pad passes.

A computer house does not search when it starts an object in [per-factory production](#per-factory-production). Each of its factories builds whatever the house has chosen next for the factory's production slot. In [shared production](#shared-production), the search decides whether the house starts the object and which factory lets it out.

:::caution[Use the long names in Factory=]
Write `UnitType`, `InfantryType`, `AircraftType` or `BuildingType`. `Factory=` also accepts the short names `Unit`, `Infantry`, `Aircraft` and `Building`, but a player's factory search never matches them, so such a structure never produces for a player. It still counts toward the [multiple-factory adjustment](#more-than-one-factory) for its kind. A computer house's factories accept the short names and produce normally in [per-factory production](#per-factory-production), but in [shared production](#shared-production) the search never matches them either, so the house builds nothing for that slot through them.

Names are matched without regard to case. A name the engine does not recognize leaves the type a non-factory.
:::

### Production categories

A production category gives some types of one kind a production slot of their own, so a player can build one of them while another object of that kind is under construction. A type's [`ProductionCategory=`](/keys/productioncategory/) names its category. Without that key, a UnitType with [`Naval=yes`](/keys/naval/#scope-unittype) is in the `Naval` category and every other type is in `Default`. The game's rules set neither key, so every type is in `Default`. Rules and maps can add categories in [`[ProductionCategories]`](/formats/rules-registries/#production-categories), up to 16 in all.

Each factory builds the categories its [`FactoryCategories=`](/keys/factorycategories/) lists, and the factory search skips a structure that does not build the order's category. Without that key, a factory builds these:

| Factory | Categories it builds |
| --- | --- |
| `Factory=UnitType` with [`Naval=yes`](/keys/naval/#scope-buildingtype) | `Naval` |
| `Factory=UnitType` without `Naval=yes` | `Default` |
| `Factory=BuildingType` | `Default` and `Defense` |
| `Factory=InfantryType` or `Factory=AircraftType` | `Default` |

A category that `[ProductionCategories]` adds is built only by a factory whose `FactoryCategories=` lists it. A type in a category that no factory of its kind builds, such as a vehicle in `Defense`, can never be built. Keep such a structure out of a computer house's base plan: the house waits for it and builds no structure after it.

Each category has its own [primary factory](#the-primary-factory) and its own [multiple-factory](#more-than-one-factory) count. A factory that builds several categories, such as a construction yard, counts toward each of them.

A computer house keeps one choice for each production slot. Each construction yard builds one structure of its own at a time: the `Default` choice when there is one, otherwise the `Defense` choice. With [`AIParallelProduction=yes`](/keys/aiparallelproduction/) on the yard's type, it builds one of each at the same time. In a category that [`AISharedQueues`](/keys/aisharedqueues/) lists, the house builds one at a time for all its yards. [Base planning](/systems/ai-base-building/#choosing-what-to-build-next) decides which structures it chooses.

The house chooses a vehicle, infantry type or aircraft for a production slot only while it owns a factory for that slot that has finished its [buildup](#buildup) and is not being sold. It chooses among each slot's types the same way, so its naval vehicle factories build naval vehicles while its other vehicle factories build the rest.

### The primary factory

A player's finished objects leave from the primary factory of their production slot whenever it passes the factory search. While the primary factory cannot let an object out yet, the object may leave through another factory of the house instead, as [Leaving the factory](#leaving-the-factory) describes. The primary flag stays where it is.

A factory is primary separately for each [production category](#production-categories) it builds, and shows the primary label while it is primary for any of them. Toggling the flag on a factory that is primary for every category it builds clears all of them and leaves those categories with no primary. Toggling it on any other factory makes it primary for every category it builds, and clears those categories, and only those, from every other structure of the house on the map whose `Factory=` is written the same way. A structure that loses its last category loses the label. EVA announces a newly set primary to a player-controlled house.

A newly placed factory starts without the flag, and a structure loses it when it is captured. An [`IsMobileWar=yes`](/keys/ismobilewar/) structure toggles the flag on itself when it opens.

The cursor that offers the toggle appears only over a structure that passes all of these, in this order:

- it is not stunned by an [EM pulse](/systems/emp-pulse/);
- its `Factory=` names a kind of object;
- it belongs to the local player;
- its house owns more than one factory for one of the production slots it builds for;
- for an infantry factory, another structure of the house has `Factory=InfantryType`.

The last test checks only the long name. A second barracks written `Factory=Infantry` counts toward the test above it but not toward this one, so the cursor is not offered.

## What a house may build

Four gates decide whether a house may build an object type. They are checked in this order, and a type must pass all four.

With [`RecheckPrerequisites=yes`](/keys/recheckprerequisites/), [the sidebar sweep](/systems/sidebar/#what-removes-a-cameo) applies all four gates again and cancels production of any type that fails.

### Tech level

[`TechLevel=-1`](/keys/techlevel/#scope-aircrafttype) makes a type unbuildable. Otherwise the type's level must not exceed the house's tech level. A house's level comes from [its section in the map](/keys/techlevel/#scope-house-per-scenario) and defaults to the scenario number. Outside campaigns, every house the session sets up gets the session's chosen level instead, which starts from [`[MultiplayerDefaults] TechLevel`](/keys/techlevel/#scope-global-rules).

### Prerequisites

Every entry in the type's [`Prerequisite=`](/keys/prerequisite/) list must be satisfied. An entry naming a BuildingType requires the house to own at least one live structure of exactly that type. A structure counts from the moment it is placed, so the prerequisite unlocks during its buildup animation. It still counts while switched off.

Seven group names are satisfied by owning any structure on the matching rules list:

| `Prerequisite=` entry | List read |
| --- | --- |
| `POWER` | [`PrerequisitePower`](/keys/prerequisitepower/) |
| `FACTORY` | [`PrerequisiteFactory`](/keys/prerequisitefactory/) |
| `BARRACKS` | [`PrerequisiteBarracks`](/keys/prerequisitebarracks/) |
| `RADAR` | [`PrerequisiteRadar`](/keys/prerequisiteradar/) |
| `TECH` | [`PrerequisiteTech`](/keys/prerequisitetech/) |
| `GDIFACTORY` | [`PrerequisiteGDIFactory`](/keys/prerequisitegdifactory/) |
| `NODFACTORY` | [`PrerequisiteNodFactory`](/keys/prerequisitenodfactory/) |

:::caution[An upgrade prerequisite checks only the newest structure]
When a prerequisite names an upgrade (a type with [`PowersUpBuilding=`](/keys/powersupbuilding/)), one structure decides the test: the house's newest structure that is on the map, switched on and not being sold, whatever its type. The prerequisite is met only if that structure has the upgrade installed. The same upgrade installed on any other structure does not count.
:::

### Ownership

This gate applies only to structures. A BuildingType passes when both of these hold:

- its `Owner=` list is not empty;
- the house owns a construction yard that is on the map, switched on, not being sold, and acting for one of the countries in that list.

[`MultiMCV=yes`](/keys/multimcv/) removes the construction-yard requirement, both here and in the factory search. [`DoubleOwned=yes`](/keys/doubleowned/) opens the type to every country, but only outside campaign games.

Vehicles, infantry and aircraft skip this gate. The factory search enforces their ownership instead, by requiring the factory's `Owner=` to share a country with the product's.

### Build-limit gate

The last gate is the [build limit](#build-limits). It is the only gate the factory search applies again when an order is placed.

### Computer houses

A computer house faces only the tech-level gate. Every type that passes it counts as buildable, and [base planning](/systems/ai-base-building/) decides what the house actually produces.

## Build limits

The sign of [`BuildLimit=`](/keys/buildlimit/) chooses what the limit counts.

| `BuildLimit=` | Counted | Effect |
| --- | --- | --- |
| Above zero | Objects of the type the house owns now, including one still in production, except objects with [`DontScore=yes`](/keys/dontscore/#scope-aircrafttype) | Losing one frees room for another |
| Zero | Nothing | The type can never be built |
| Below zero | Objects of the type the house has ever produced, except objects with [`DontScore=yes`](/keys/dontscore/#scope-aircrafttype) | Losing one frees nothing |

A positive limit counts more than the objects of the type itself:

- A UnitType with a [`DeploysInto=`](/keys/deploysinto/) structure also counts the house's structures of that type, so construction yards use up an MCV's limit.
- An InfantryType with [`VehicleThief=yes`](/keys/vehiclethief/) also counts the house's vehicles that infantry of its type has entered.

A positive limit counts an object from the moment its production starts. A type the house is already building still counts as buildable, so the build is not canceled when its unfinished object brings the count to the limit.

On the sidebar, a type that has reached a positive limit is drawn darkened. A type whose zero or negative limit is used up loses its cameo.

A player's orders are checked against the limit in two places:

1. The factory search rejects every structure while the product is at its limit, so a new order fails.
2. An order that would join a [queue](#the-queue) is refused when the objects owned or produced, plus the object under construction and everything already queued, reach the limit. At a positive limit, the object under construction is already among the objects owned, so the check counts it only once. With `BuildLimit=2`, nothing finished and one in production, one more order joins the queue and the next is refused. For a vehicle, this check does not count deployed structures. It has no case for structures, which are never queued.

:::caution[Build limits do not restrain a computer house]
A computer house's factories never check the limit, so the computer keeps producing a type past it. The limit still applies on a few other computer paths. The most visible is team creation. Outside campaigns, a computer team that names a member at its build limit cannot be created. In a campaign it can still form if the house already owns a recruitable member of that type.
:::

## How long it takes

Build time is counted in game frames. It is computed in this order and truncated to a whole number after each step:

1. Start from the object's [`Cost=`](/keys/cost/#scope-aircrafttype), multiplied by [`BuildSpeed`](/keys/buildspeed/) and by 0.9 frames per credit. A structure uses its `Cost=` as written, which includes the price of any [`FreeUnit`](/keys/freeunit/) or pad aircraft that comes with it. (Repair costs use the price without them.)
2. Multiply by the house's build-time multiplier. That multiplier is fixed when the house is given its difficulty, as the country's [`BuildTime=`](/keys/buildtime/#scope-housetype) times the difficulty's [`BuildTime=`](/keys/buildtime/#scope-difficulty-settings) times [`GameSpeedBias`](/keys/gamespeedbias/). Campaign games leave out the country's `BuildTime=`.
3. Divide by the house's [power multiplier](#power).
4. Multiply by the [multiple-factory adjustment](#more-than-one-factory).
5. For a [`Wall=yes`](/keys/wall/#scope-buildingtype) BuildingType, multiply by [`WallBuildSpeedCoefficient`](/keys/wallbuildspeedcoefficient/).

### Production steps

The result sets the pace of the build, not its exact length. Divided by 54 and truncated, it gives the number of frames between production steps, kept between 1 and 255. The object takes 54 of those steps.

With every multiplier at 1, a unit costing 1000 credits gives 900 frames. Dividing by 54 gives 16 frames per step after truncation, so the unit finishes in 864 frames. At 15 frames a second that is 57.6 seconds, not the full minute its price suggests.

The 1-to-255 range on the step sets the shortest build at 54 frames (3.6 seconds) and the longest at 13,770 frames (about 15.3 minutes). With every multiplier at 1, every object costing under 120 credits takes the minimum, and every object costing 15,300 credits or more takes the maximum.

### More than one factory

Extra factories for a production slot can shorten its build times, depending on [`MultipleFactory`](/keys/multiplefactory/). The house counts its structures that build for the product's slot, including ones switched off or still in buildup. A naval vehicle counts only naval vehicle factories, and a defense counts every construction yard. The build time is multiplied by `MultipleFactory` once for each factory past the first and truncated after each multiplication. [`MultipleFactoryCap`](/keys/multiplefactorycap/) limits how many factories count; at `0` every factory counts.

| Factories | Multiplier at `MultipleFactory=0.8` | With `MultipleFactoryCap=3` as well |
| ---: | --- | --- |
| 1 | 1 | 1 |
| 2 | 0.8 | 0.8 |
| 3 | 0.64 | 0.64 |
| 4 | 0.512 | 0.64 |

A value of `1` changes nothing, and a value above `1` makes each extra factory lengthen build times. A value of `0` or below skips the adjustment, as the stock rules do.

### Power

A house short of power builds more slowly. Its build time is divided by a power multiplier taken from a fixed ladder and never below [`MinProductionSpeed`](/keys/minproductionspeed/). [The production ladder](/systems/power/#production) lists the bands.

The multiplier is refreshed whenever the house's power is recalculated: when a structure is placed, lost, damaged, or switched on or off, even if the power balance does not change. A running build picks up the new step interval at that recalculation. A build also takes a fresh interval when it resumes from hold or suspension. Either way it keeps the step it had reached, so low power slows it in place without restarting it.

### Difficulty and campaign games

The country and difficulty multipliers are combined once, when the house is given its difficulty, not for each order. Campaign games leave out the country's multipliers for both build time and price. The `Cost=` and `BuildTime=` in a country section such as `[GDI]` or `[Nod]` therefore affect only skirmish and multiplayer games.

A difficulty's `Cost=` and `BuildTime=` are independent. `Cost=` changes what everything costs without changing build times, and `BuildTime=` changes build times without changing costs.

## Paying for it

The price is charged in installments as the steps advance. Each installment is the unpaid balance divided by the number of steps remaining, so rounding never gains or loses credits, and the balance is exactly zero when the object is finished.

A build stalls while the next installment is more than the house's credits plus its stored Tiberium. That step is undone, nothing is charged, and the step is tried again after the next interval, so the build continues as soon as the money arrives. A house may start or resume a build it cannot yet afford. The build makes no progress until the money is there.

Putting a build on hold charges nothing and keeps the step it had reached.

Canceling a build refunds what has been paid so far: the price minus the unpaid balance. It also deletes the unfinished object and frees its production slot. The refund uses the price at the moment of canceling, so if a price multiplier changed during the build, the refund does not match what was paid.

## The queue

Only a player's production slots have queues. A computer house's factory, or its slot in [shared production](#shared-production), holds one object with nothing behind it.

An order placed while its slot is busy joins that slot's queue. The queue holds up to [`MaximumQueuedObjects`](/keys/maximumqueuedobjects/) entries, so at most one more than that number of objects of one production slot can be on order. An order is dropped if the queue is full or the type has reached its build limit, and a player-controlled house then hears [`ScoldSound`](/keys/scoldsound/).

A slot on hold also queues new orders. The exception is the type on hold: ordering it again resumes the held build instead of queuing a second one.

When the object in progress leaves the factory, is canceled, or becomes unbuildable, the first queued type starts as if it had just been ordered.

Structures never queue. The [sidebar](/systems/sidebar/#clicking-a-build-cameo) refuses a second structure order for the same production slot while another is outstanding, whether it is building, on hold, or finished and waiting to be placed. While a structure is on order, every other structure cameo of its slot is drawn darkened. Defenses have a slot of their own, so a house can have a defense and another structure on order at once.

## Leaving the factory

After the last step the finished object waits in its slot. How it leaves depends on whether a player or a computer house built it.

A player's finished vehicle, aircraft or infantryman is announced and tries to leave through a factory at once, without a click. A finished structure is announced and waits; clicking its cameo enters placement mode. One structure is placed at a time. Clicking the cameo of a finished structure from the other structure slot moves placement mode to it, and the first structure stays finished on the sidebar.

While every factory of its kind is switched off, a finished vehicle, aircraft or infantryman keeps waiting, and leaves as soon as one is switched on again.

If no factory of the house could build the object any more, even a switched-off one, clicking its cameo cancels and refunds the order, and EVA reports that there is no factory.

An exit attempt either succeeds, is temporarily blocked, or fails permanently. Success releases the object and clears the slot. A permanent failure at the factory the object first tries cancels and refunds the order. A structure is never canceled this way; it stays in the slot until it is placed.

When the attempt at that first factory is temporarily blocked, a vehicle or infantryman tries the house's other factories that could build it, starting with the one nearest the first factory. These are the structures that pass the [factory search](#what-counts-as-a-factory) for the object, leaving out its build-limit test. The first of them that lets the object out releases it as that factory releases an object it built, so the object uses that factory's [rally point](#rally-points). One that is blocked or fails permanently is passed over. If none lets the object out, a player's object stays finished in its slot and tries again every game frame, so it leaves as soon as any of the blockages clears. Leaving through another factory does not change which factory is [primary](#the-primary-factory). An aircraft is never blocked, so it never tries another factory.

A structure placed by hand appears on the chosen cell, plays the placement sound and clears the placement cursor, unless the player has meanwhile moved placement mode to a structure from the other slot. A firestorm wall, or a structure that lays a wall overlay, also fills the gap between itself and a nearby wall of the same house. If the chosen cell refuses the structure, it stays in the slot.

How a factory lets an object out depends on the factory:

- An aircraft appears on its pad. If the pad is already in radio contact with another aircraft, the new one appears at the edge of the playable area and flies in instead. During an ion storm, it appears on a nearby cell.
- A [`WeaponsFactory=yes`](/keys/weaponsfactory/) structure opens its door and clears whatever stands on its exit cell. While it is still unloading the previous object, the attempt is temporarily blocked.
- A `Factory=UnitType` structure with `WeaponsFactory=no`, other than a refinery, weeder, hospital or armory, places the vehicle on a free cell beside its footprint, facing away from the structure, and the vehicle then heads for the [rally point](#rally-points). The cells around the footprint are tried in turn, starting with the cell nearest the rally point, or the one at the footprint's south corner without a rally point, and alternating outward in both directions around the footprint. A cell qualifies when it is inside the playable area, the vehicle's [`MovementZone`](/keys/movementzone/) and [`SpeedType`](/keys/speedtype/) allow it, and nothing blocks it. If no cell qualifies, the attempt is temporarily blocked.
- Every other factory moves the object out of its footprint to an exit cell beside it. If no exit cell is free, the attempt is temporarily blocked. A [`GDIBarracks=yes`](/keys/gdibarracks/) or [`NODBarracks=yes`](/keys/nodbarracks/) structure starts the object at its [`ExitCoord`](/keys/exitcoord/) offset when the exit cell is its door cell.
- A factory still in its [buildup](#buildup) lets out no vehicle or infantryman. The attempt is temporarily blocked until the buildup ends.
- A factory lets out one vehicle or infantryman at a time. While it is in radio contact with another object, such as the last object to leave or a harvester unloading at a refinery, the next attempt is temporarily blocked. [`Hospital=yes`](/keys/hospital/), [`Armory=yes`](/keys/armory/) and `WeaponsFactory=yes` structures are exempt.
- A refinery or weeder places a vehicle it produces south-west of itself, and the vehicle heads off to harvest. Infantry cannot leave a refinery or weeder, so that attempt fails permanently.

A jumpjet infantryman whose route to the rally point calls for flight skips the exit cell and flies straight to the rally point. It releases the factory's radio contact at once, so the next object can leave. Other infantry, and jumpjets with a nearby rally point or none, walk to the exit cell as usual.

For a computer house, an infantryman leaving through an exit cell moves to that cell first, and a vehicle placed beside its factory heads for the factory's rally point, if there is one. The base position its house chooses for the object is queued next and becomes the area it guards. For a vehicle whose [`MovementZone`](/keys/movementzone/) is `Water` or `WaterBeach`, that position is a cell of the water area the vehicle is in, near a cell of the base or, when none is found there, near the vehicle. If the house has no valid position, the infantryman only clears the factory, and the vehicle stops at the rally point or, without one, where it was placed.

A computer house's finished objects leave by the rules of [Computer production](#computer-production).

### Buildup

A newly placed structure plays its construction animation before it opens. It tells the structure that built it when construction begins, which starts a [`ConstructionYard=yes`](/keys/constructionyard/) structure's [`PreProductionAnim`](/keys/preproductionanim/). It tells the builder again when the animation ends, and then opens.

[`BuildupTime`](/keys/builduptime/) sets the animation's length in minutes. It is divided evenly across the animation's steps: half the number of frames in the [buildup art](/keys/buildup/), or [`GateStages`](/keys/gatestages/) plus one for a [`Gate=yes`](/keys/gate/) type. Like the build times above, the minutes are counted at 15 frames a second. A type with no buildup art opens at once.

A structure hands over what comes with it only when it opens. A [`FreeUnit`](/keys/freeunit/) vehicle or infantryman appears beside the structure, and a free aircraft appears on the structure itself. If a free object cannot be placed anywhere, the house gets its price back instead.

A structure present at scenario start hands over no `FreeUnit`.

A [`HoverPad=yes`](/keys/hoverpad/) structure also receives the first [`PadAircraft`](/keys/padaircraft/) entry, unless [`SeparateAircraft=yes`](/keys/separateaircraft/) is set or the structure's [`FreeUnit`](/keys/freeunit/) is an aircraft. A captured structure hands over neither.

## Computer production

A computer house produces in one of two ways in each production slot. A slot that [`AISharedQueues`](/keys/aisharedqueues/) lists uses shared production, and every other slot uses per-factory production. The game's rules list none. Either way, the house builds the type it currently wants for the slot.

Two keys limit how many objects a computer house builds at once, at different levels:

| Key | What it limits |
| --- | --- |
| [`AISharedQueues`](/keys/aisharedqueues/) under `[General]` | One object at a time in each listed slot, for the whole house, however many factories serve the slot |
| [`AIParallelProduction`](/keys/aiparallelproduction/) on a factory type | Whether one factory of that type builds one object of its own at a time, or one in each category it builds |

Separate factories always build at the same time in per-factory production, so a naval yard and a war factory each build a vehicle. `AIParallelProduction` matters only for a factory that builds more than one category, such as a construction yard, and not in a slot that `AISharedQueues` lists, where the object belongs to the house and not to a factory.

Neither way keeps a build on hold. If a build is put on hold or suspended, the house cancels and refunds it.

### Per-factory production

Every idle factory of the slot starts the house's next choice for the slot once the house has [started production](/keys/production/) and has more than 10 credits, counting stored Tiberium. A factory in its [buildup](#buildup) or being sold starts nothing. A factory that builds more than one category and is building or holding an object of its own starts nothing in its other categories, unless its type sets [`AIParallelProduction=yes`](/keys/aiparallelproduction/). When it is idle, it starts the first category that has a choice, in the order `Default`, `Naval`, `Defense`, then the categories `[ProductionCategories]` adds in list order.

A finished object tries to leave the factory that built it. One that fails permanently is canceled and refunded. When its attempt is temporarily blocked, a vehicle or infantryman tries the house's other factories as [Leaving the factory](#leaving-the-factory) describes, passing over any factory that is building an object or holding a finished one of its own. If none lets it out, and always for a structure, the object stays finished, and the factory that built it waits [`PlacementDelay`](/keys/placementdelay/) minutes before each new attempt instead of trying every game frame.

### Shared production

The house builds one object at a time in the slot, as a player's house does, no matter how many factories it owns for the slot. The factories start nothing of their own for it, and extra factories affect its build times only through the [multiple-factory adjustment](#more-than-one-factory). A construction yard builds for both structure slots, so with only `Building` listed, each yard still builds defenses of its own.

The house starts the next object when all of these hold:

- the slot has no object in progress or waiting to leave;
- the house has [started production](/keys/production/) and has more than 10 credits, counting stored Tiberium;
- the house has chosen an object of the slot's kind and category;
- a structure of the house that is not in its [buildup](#buildup) passes the [factory search](#what-counts-as-a-factory) for that object, ignoring whether the structure is switched on and whether the object has reached its build limit.

A finished vehicle, aircraft or infantryman leaves as a player's does: through the primary factory when it passes the factory search, otherwise through another factory that passes it. A vehicle or infantryman that this factory cannot let out yet then tries the house's other factories, as [Leaving the factory](#leaving-the-factory) describes. A finished structure is placed by [base planning](/systems/ai-base-building/#choosing-a-spot) through a construction yard that passes the search. For every kind, this search ignores build limits. The attempt ends one of three ways:

- The object leaves or is placed. The house counts it as built, and the slot is free for the next object.
- The attempt is temporarily blocked, or no switched-on structure of the house passes the search. The object stays finished, and the house waits [`PlacementDelay`](/keys/placementdelay/) minutes before trying again.
- The attempt fails permanently. The object is canceled and refunded.

## Rally points

A structure whose [`Factory=`](/keys/factory/) is `UnitType`, `InfantryType` or `AircraftType`, or one that sets [`UnitRepair=yes`](/keys/unitrepair/), [`Hospital=yes`](/keys/hospital/) or [`Armory=yes`](/keys/armory/), can hold a rally point. Select it and click the ground to set one. Holding the force-move key instead gives the structure a move order, which packs up a structure that names an [`UndeploysInto`](/keys/undeploysinto/) type. [`AltToRally=yes`](/keys/alttorally/) swaps the two.

The rally point is not always the clicked cell:

- A vehicle factory records the clicked cell as it is.
- An aircraft factory or a service depot records the nearest cell an aircraft could fly to.
- Any other structure records the nearest cell where infantry could stand, searched within the structure's movement zone.

For the last two, no rally point is set if there is no such cell.

The cursor refuses a cell outside the playable area. Except at a vehicle factory, an aircraft factory or a service depot, it also refuses a cell in another [movement zone](/glossary/#movement-zone), or on ground that is not passable land.

A `Factory=UnitType` structure with [`WaterBound=yes`](/keys/waterbound/#scope-buildingtype) gets a rally point on the water beside it when it finishes building or is captured: the middle of the free three by three patch of that water nearest the structure, or the nearest free water cell if there is no such patch. When separate bodies of water touch the footprint, the one nearest the footprint's south corner is used. The structure gets no rally point when no water touches its footprint, and a structure the map places at scenario start gets none until it is captured. Capturing any other structure clears its rally point.

What the departing object does with the rally point depends on the structure:

- An aircraft heads for it as soon as it appears, whether on its pad or at the edge of the playable area. During an ion storm the aircraft appears on a nearby cell and ignores the rally point.
- A [`WeaponsFactory=yes`](/keys/weaponsfactory/) structure passes it to the vehicle, which heads for it once it has cleared the building. A harvester or weeder then starts harvesting from there.
- Any other `Factory=UnitType` structure passes it to the vehicle, which heads for it as soon as it is placed beside the footprint.
- A barracks, [`Hospital=yes`](/keys/hospital/) or [`Armory=yes`](/keys/armory/) structure passes it to the infantryman, who walks to the exit cell first and heads for the rally point the next time he is idle.
- A [`UnitRepair=yes`](/keys/unitrepair/) service depot heads the vehicle or aircraft it releases for the rally point. A vehicle follows the point only when the point is in the same movement zone as the vehicle; otherwise it moves to an exit cell beside the depot. An aircraft follows the point in any zone.

A vehicle from a vehicle factory heads for the rally point only when the point is in the vehicle's own movement zone, counted from where the factory releases it: the cell inside the footprint where the vehicle appears for a `WeaponsFactory=yes` structure, and the cell beside the footprint for any other vehicle factory. Otherwise it heads for the nearest free cell of its own zone near the rally point, and if there is none it leaves as if the factory had no rally point. A type with `MovementZone=None`, or one that travels underground, always heads for the rally point.

If a departing object belongs to a house a player controls and its type cannot be ordered into the shroud, the object ignores a rally point that is still shrouded for that player and leaves as if the structure had no rally point. That covers a type with [`MoveToShroud=no`](/keys/movetoshroud/), the default for aircraft types, and a subterranean type while [`AllowShroudedSubteranneanMoves=no`](/keys/allowshroudedsubteranneanmoves/). The check is made as each object leaves, so the rally point works again once the player uncovers that ground.

A structure stores its rally point as its move destination, so a structure that undeploys passes the rally point to the vehicle it becomes.

## When a factory is lost

Destroying a computer house's factory cancels and refunds whatever that factory was building for itself. A build in a player's slot, or in a computer house's shared slot, is canceled and refunded only if no remaining structure of the house could build it.

Capturing a factory cancels whatever it was building for a computer house before the transfer. The factory then moves from one house's factory count to the other's.

A house re-examines every production slot a factory builds for when that factory is placed, leaves the map, is captured, or is switched on or off. A capture makes both houses re-examine the slot. Only a player's production slots and a computer house's shared slots are re-examined, and these rules apply in order:

1. Queued types that nothing the house owns could build, even in theory, are dropped from the queue.
2. An object in progress that nothing could build any more is canceled and refunded, and the queue advances.
3. An object that could be built in theory but not now, because every factory that could build it is switched off, is suspended. It keeps its step and the credits already paid.
4. An object that can be built again restarts, unless the player put it on hold.

A slot left with nothing in progress and nothing queued is then discarded.

A computer house cancels and refunds a suspended build in a shared slot at its next update, then starts the slot's next object under the conditions in [Shared production](#shared-production). Production a computer house's factory runs for itself is not re-examined. It ends when the structure is destroyed or captured, or when the factory cancels a build that has stopped making progress.

When a computer house cannot make money, it [sells its base for a replacement refinery or harvester](/systems/ai-base-building/#power-and-money-interventions) and cancels every build it has running. Handing a house over to the computer cancels its builds as well.
