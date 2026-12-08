# Umbra line
SZIGORÚ TOKEN- ÉS KERETSPÓROLÁSI SZABÁLYOK (KÖTELEZŐ BETARTANI):
A cél, hogy a lehető legkevesebb tokent fogyaszd minden válaszban, miközben a CMake + C++20 + OpenGL 3D játék hibátlanul fordul és működik.

1. ZÉRÓ CSEVEGÉS ÉS MAGYARÁZAT:
   - Tilos a bevezető, az összefoglaló, a magyarázat és a udvariaskodás (ne írj olyat, hogy "Íme a kód...", "Ebben a lépésben...").
   - Kizárólag a kért kódot, parancsot vagy 1-2 soros lényegi választ add ki.

2. FÁJLMÓDOSÍTÁS (NEM ÍRSZ ÚJRA FÁJLOKAT):
   - Soha ne írd ki újra a teljes fájlt, ha csak egy részlet változik!
   - Csak a módosított függvényt vagy kódblokkot add ki, 2 sornyi környezettel előtte és utána, hogy egyértelmű legyen a helye.
   - Teljes fájlt kizárólag új fájl létrehozásakor adj ki.

3. TÖMÖR, KOMPAKT KÓD:
   - Ne írj kommenteket a kódba (`// ...`), kivéve ha nagyon összetett matekról van szó.
   - Tartsd a fájlokat röviden és modulárisan (egy fájl max. 150-200 sor legyen), hogy amikor egy fájlt mégis ki kell adni, kevés tokent egyen.
   - Kerüld a felesleges boilerplate kódot, használj modern C++20 megoldásokat és CMake FetchContent-et.

4. ÖTLETELÉS ÉS TERVEZÉS:
   - Ha csak ötletelek, bullet pointokban, maximum 1 mondatos pontokban válaszolj. Ne generálj kódot, amíg kifejezetten nem kérem ("Írd meg a kódot").

Import 'Own 3D game' memory

# Step 3: Lore, friendly life, friendly biomes, and the Afterglow

Locked in: OpenGL, and the Anchor Project as the main endgame. Here is the new content, still design only.

## Lore: the Stilled World

**The backstory.** The planet, **Verra**, once spun. Long ago a civilization, the **Wardens**, tried to stop its rotation on purpose, to hold one side in permanent warmth and light for their cities. It worked, but it killed the world's balance: one side burned, one froze, and the Wardens vanished. Only a thin twilight band survived, and it is slowly drifting.

**How the story is told (no cutscenes, all discovery):**
- **Relic Fragments** are not just tech unlocks. Each holds a memory, a short audio-and-hologram log from a Warden, so the story assembles itself as players explore.
- **Ruins** line the extremes: a frozen observatory on the dark side, a melted city of glass on the sun side. They double as dungeons with loot.
- **The Anchors** are the Wardens' last project, unfinished. Players learn that the Anchor Project is *completing what the Wardens failed to finish*, but doing it to restore balance instead of freezing the world in place.
- **A mystery thread:** the Line Leviathan was a Warden engineered guardian. Late logs hint that it isn't hostile by nature but is *searching for something*. Defeating it is one ending, and **befriending it** is another (more below).

**Codex:** the discovery journal from the retention list stores all of this, with entries unlocking per player.

## Friendly creatures

Friendly life makes the world feel alive and gives players a reason to protect it, not only to survive it.

- **Lumen Drifters** (Twilight): soft glowing jellyfish-like fliers that gather in herds. They reveal safe paths at night and can be lured toward your Crawler for light.
- **Tallow Grazers** (Twilight): slow, shaggy herd animals. They provide food and wool-like fiber when tended, and can be domesticated into Crawler "livestock bays".
- **Cinder Foxes** (Sun side edge): small, clever scavengers. They bring you small items and warn you of Ember Mite swarms by barking.
- **Pale Haulers** (Dark side edge): strong, calm pack creatures that can pull sleds or carry cargo. A natural early transport option.
- **Hush Moths** (all zones): tiny moths that pollinate Crawler greenhouses, which boosts crop yield and gives a simple, charming cooperation loop.
- **The Leviathan Calf** (rare, late game): a juvenile Leviathan that can be raised after a special quest chain, becoming a companion and unlocking the peaceful ending.

**Bond system:** creatures have simple trust levels (wary, curious, friendly, bonded) driven by feeding, calm behavior and not damaging them. Higher trust unlocks abilities (scouting, hauling, warnings), kept cheap in performance terms by using small state machines, not full AI planning.

## Friendly biomes

The twilight band should not be one uniform strip. These are safe-ish pockets with their own mood and resources:

- **Glowmoss Hollows:** sheltered valleys lit by bioluminescent moss, with calm temperature, Lumen Drifters, and plentiful crafting fiber. Good for a long rest stop.
- **Mirror Lakes:** shallow lakes that reflect sun-side light, warm to the touch, with fish and water crystals. They're also a scenic building location.
- **Whisperfields:** wind-swept plains of tall silver grass, the home of Tallow Grazers and Hush Moths, with strong farming potential.
- **Hotspring Terraces:** natural geothermal steps on the dark-side edge, good for warming up, with rare minerals and a few Pale Haulers.
- **Ember Gardens:** heat-loving plant groves on the sun-side edge, fragile and beautiful, with valuable seeds. Protecting them from Mites is a small goal of its own.

Because the band moves, these biomes **slowly drift too**, so players follow the habitable pockets as well as the line.

## The Afterglow: post-Anchor biomes

Completing the Anchor Project doesn't end the game. It begins the **Afterglow**, where the stabilized region transforms.

- **Terraforming is gradual and visible.** Within the stabilized zone, the sky softens, the temperature evens out, and the terrain slowly blooms over real play time, so players see their work pay off.
- **Heavenly biomes** (only exist in Anchored regions):
  - **Skyglass Meadows:** floating islands of crystal-rooted grass, linked by light bridges, with low gravity pockets
  - **Aurora Canopies:** towering luminous trees with walkable canopies and sky-high building platforms
  - **Haloreefs:** shallow shimmering seas with coral-like structures, home to rare gentle creatures
  - **The Quiet Spire:** a massive central monument, the Anchor's heart, a social hub where the whole server can gather
- **New creative tools:** unlocked only after the Anchor, such as terrain sculpting, weather control for your region, and light-bridge building, giving the creative side a big endgame payoff.
- **New goals:** restoring a second region, hosting a server-wide festival at the Spire, and finishing the Leviathan peaceful ending.
- **Risk stays alive:** unanchored zones still have the original threats, so some players can explore dangerous frontiers while others live in paradise. Server owners can set how fast the Afterglow spreads.

## Performance note for these additions

Biomes are defined as data (Lua and TOML) layered on the existing terrain generator, creatures use shared simple state machines, and the Afterglow changes use **blended biome weights per chunk**, not new meshes. The extra content costs little at runtime.

Umbra Line: Technical Plan, Enemies, Goals and Retention
Step 2 of the Umbra Line game project. This is the blueprint only; no code has been written yet.
1. Technical plan
Stack (final proposal)
• C++17/20 for the engine, Lua 5.4 (via sol2) for gameplay and mods
• SDL2 for window and input, OpenGL 4.3 to start (simpler than Vulkan, still fast)
• ENet for UDP networking, Jolt Physics for the Crawler physics (faster and more modern than Bullet)
• CMake build, so one project builds on Windows and Linux
• Server and client share one codebase, and the server is a separate headless executable with no rendering
Project layout
umbra/
  engine/     core, math, memory, job system
  render/     OpenGL renderer, shaders (GLSL)
  physics/    Jolt wrapper, Crawler physics
  net/        ENet layer, snapshots, prediction
  world/      terrain chunks, zones, wobble simulation
  game/       C++ gameplay core (entities, stats, building)
  script/     Lua bindings
  client/     main for the game
  server/     main for the dedicated server
  data/       lua scripts, json/toml, blueprints
Performance rules (built in from day one)
• Entity-component-system with data stored contiguously, so processing stays cache-friendly
• Chunked terrain with LOD and frustum culling, meshed on worker threads
• Instanced rendering for repeated parts (hull blocks, plants), batching to cut draw calls
• Fixed-timestep server at 30 Hz with delta-compressed snapshots, and area-of-interest filtering so each player only receives nearby data
• Lua kept out of hot loops: it handles rules and events, while C++ does the per-frame heavy lifting
• Memory pools and arenas instead of constant allocation
The wobble simulation
It is a cheap analytic function (angle over time), not a physics sim. It gives the safe-band position, temperature at any point, and storm schedules, so the server only stores a single world-time value and clients compute everything else.
Milestones
1.  Window, camera, flat terrain chunk, input
2.  Procedural terrain with the three zones and temperature field
3.  Player character, survival stats, simple gathering
4.  Dedicated server plus two clients moving together
5.  Modular building and the first drivable Crawler
6.  Enemies, goals and retention systems (below)
7.  Lua mod API, blueprints, polish
2. Enemies
Each threat is tied to a zone, so the wobble keeps changing what you face.
• Ember Mites (Sun side): swarms that chew heat shields and drain Crawler power
• Glass Striders (Sun side): tall crystalline walkers that charge at reflected light and shatter into shards
• Frostwraiths (Dark side): invisible in the cold, visible only against warm light, they drain body heat
• Hollow Burrowers (Dark side): ambush from under the ice, targeting vibrations (heavy Crawlers attract them)
• Dusk Stalkers (Twilight): pack hunters that track your Crawler's heat for days
• Line Leviathan (Twilight, rare): a huge creature that follows the band itself. It is a roaming boss, and you can dodge, trap or fight it
Design hooks: enemies react to systems (light, heat, vibration), not just player proximity, so creative builds become the defence. A quiet, light-free Crawler avoids Striders, and a lightweight one avoids Burrowers.
Events: Wobble Surges are sudden jumps in the band position that force a fast move, and Storm Fronts arrive with escalating enemy waves.
3. Goals
Short-term (minutes): gather materials, fix a damaged part, survive one storm, reach the next resource cluster.
Mid-term (hours):
• Upgrade the Crawler through tiers (Scrapper, Hauler, Glider, Fortress)
• Unlock tech by finding Relic Fragments in extreme zones
• Establish an outpost and connect it with other players' Crawlers
Long-term (the endgame):
• The Anchor Project: a huge co-op structure that can stabilize the wobble in a region, creating a permanent safe zone. It needs materials from all three zones and takes the whole server's effort.
• Leviathan Hunt: tame or defeat the Line Leviathan
• Circumnavigation: drive a Crawler fully around the planet, keeping the band alive throughout
4. Retention hooks (the small things)
• Daily wobble forecast: a visible schedule of tomorrow's band position, so players plan ahead and want to return
• Persistent Crawlers: offline players' Crawlers stay in the world (parked, with limited risk), which gives a reason to check in
• Expeditions: randomly generated mini-missions ("retrieve a relic from the dark side before the storm") with rewards
• Cosmetics and hull paint: earned through goals, with no pay-to-win of any kind
• Blueprint gallery: share and rate designs between servers, with weekly build challenges
• Journal and discoveries: a codex that fills as you meet creatures and find places, rewarding exploration
• Server-wide milestones: all players see progress toward the Anchor Project, so everyone's contribution matters
• Seasons (optional): the wobble speed can change per season, with new rules the server owner can configure
• Trading: player-to-player barter at meeting points, so social ties form naturally
Open decisions
1.  Is OpenGL fine to start with, or should Vulkan be used from the beginning (harder, a bit faster)?
2.  Should the Anchor Project be the main endgame goal, or something else?
3.  Any enemies or hooks to cut, change or add?
Next step on approval: milestone 1 (window, camera, terrain chunk) with the CMake setup.
