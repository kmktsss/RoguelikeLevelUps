# Roguelike Level Ups
**A roguelike-inspired perk progression system for Skyrim.**
![A roguelike-inspired perk progression system for Skyrim.](screenshots/main.png)


Roguelike Level Ups is an SKSE plugin built using [CommonLibSSE-NG](https://github.com/CharmedBaryon/CommonLibSSE-NG) that completely changes how perks are acquired in Skyrim.

Instead of manually selecting perks from the vanilla perk trees, the mod presents you with a selection of four randomly generated perks whenever you have unspent perk points.

Choose your perks, adapt your build, and embrace the randomness!

The plugin also features a customizable, collapsible selection interface, additional perk tree information for build planning, and support for multiple languages.

**Supported game versions:**
- Skyrim SE 
- Skyrim AE
- Skyrim VR
See [Compatibility](#-compatibility) for more information.

---

## Screenshots

**Vanilla perk selection is disabled while the mod is active.**

![Vanilla perk selection blocked](screenshots/1.png)

**The main interface displaying four randomly generated perk choices. With PrismaUI or MagelightUI**

![Random perk selection interface](screenshots/2.png)

**The main interface displaying four randomly generated perk choices. With Vanilla MessageBox with Oathvein UI**

![Random perk selection interface](screenshots/4.png)

**Minimized interface displaying the hotkey used to toggle it and the number of unspent perk points. With PrismaUI or MagelightUI.**

![Minimized perk selection interface](screenshots/3.png)

---

## Features

- **Randomized Perk Selection** — Choose from four randomly generated perks instead of browsing the vanilla perk trees.
- **Dynamic Perk Pool** — Only perks currently available for your character are considered.
- **Customizable Interface** — Minimize or restore the perk selection window using a configurable hotkey.
- **Perk Tree Information** — View perk connections and requirements to help plan your character build.
- **Localization Support** — Supports multiple languages and allows users to create their own translations.
- **Seed-Based Randomization** — Randomized selections are reproducible across save/load cycles.
- **UI Customization** — Customize interface colors, dimensions, and fonts using CSS.
- **Available for multiple UI Apis** — Available for PrismaUI/MagelightUI APIs and supports Vanilla UI.
---

## Requirements

- [[MANDATORY] SKSE64](https://skse.silverlock.org/)
- [[MANDATORY] Address Library for SKSE Plugins](https://www.nexusmods.com/skyrimspecialedition/mods/32444)
- [[OPTIONAL] Prisma UI - Next-Gen Web UI Framework](https://www.nexusmods.com/skyrimspecialedition/mods/148718)
- [[OPTIONAL] Magelight UI](https://www.nexusmods.com/skyrimspecialedition/mods/193303)

Make sure to install all required dependencies before launching the game.

---

## Installation

1. Download the latest release.
2. Install the mod using your preferred mod manager (Mod Organizer 2 / Vortex).
3. Make sure all required dependencies are installed.
4. Launch Skyrim through SKSE.

---

## Configuration

### RoguelikeLevelUps.ini

The plugin provides basic configuration through `RoguelikeLevelUps.ini`.

| Setting | Description |
|---|---|
| `iKeyOpenCloseMenu` | Keyboard key mapping index used to minimize or restore the perk selection interface. Uses Skyrim's internal key mapping indices. |
| `sLanguage` | Language identifier used to select the corresponding translation file. Must match the language name in the `MODNAME_LANGUAGE.json` filename. |
| `sUIHost` |  You can configure the UI backend used by the mod. If the selected framework's DLL is not detected the plugin will fall back to Vanilla UI. In Auto mode, the plugin automatically selects an available framework in the following priority order: PrismaUI -> MagelightUI -> Vanilla|
### Localization

Translations are stored in the `Translations` directory.

You can modify existing translations or add your own by creating a new `MODNAME_LANGUAGE.json` file.

Make sure your translation follows the existing JSON structure and naming convention.

The language identifier specified in `RoguelikeLevelUps.ini` must match the corresponding translation filename.

### UI Customization

The interface can be customized using CSS.

Navigate to:

`PrismaUI/views/RoguelikeLevelUps/styles/`

Here you can modify:
- Interface colors
- Window dimensions
- Fonts and text sizes
- Other visual elements

You can also modify other files inside:

`PrismaUI/views/RoguelikeLevelUps/`

**Important:** When modifying JavaScript files, do not rename or remove the core functions used by the Prisma UI API. Doing so may break communication between the interface and the plugin.

---

## How It Works
### 1. Perks Initialization
When the game starts, the plugin scans vanilla Actor Values and collects the available perk trees.
### 2. Random Seed Generation
When starting a new game, the plugin generates a random seed and associates it with the current save.
This seed is used by the plugin's pseudorandom number generator (PRNG) to determine perk selections.
### 3. Perk Selection
Whenever you have unspent perk points, the plugin automatically opens its selection interface when you close the vanilla perk menu or load a save.
Four perks are pseudorandomly selected from the pool of perks currently available to your character.
After each generation, the internal seed is updated.
### 4. Save/Load Persistence
The current random seed is stored in your save file.
When loading a save:
If a previously stored seed exists, it is restored and reused.
If no seed is found, a new random seed is generated.
Important: The seed does not store specific perk selections. Instead, it reproduces the pseudorandom numbers used during generation.
The actual perk pool is dynamically determined by your character's current progression. This means that if your character's skills or available perks change between saves, the same pseudorandom indices may correspond to different perks.
### 5. Randomization Distribution
Both the random and pseudorandom number generators used by the plugin are designed to provide an approximately uniform distribution.
There are no intentional preferences or weighting towards specific perk trees or individual perks.
### 6. Vanilla-way perk learning restriction
The mod prevents you from learning perks that are already registered in RLU perk database. If you attempt to learn one through the vanilla perk menu, the mod will block the action and notify you that you need to close the menu. Perks not registered in the database can still be learned normally.

---

## Compatibility

### Perk Overhauls

The plugin is designed to work with perk overhauls that modify or expand the vanilla perk trees.

The following mods are known examples:

- [Ordinator - Perks of Skyrim](https://www.nexusmods.com/skyrimspecialedition/mods/1137)
- [Vokrii - Minimalistic Perks of Skyrim](https://www.nexusmods.com/skyrimspecialedition/mods/26176)
- [Paths of Empyrean - Roleplay Perk Overhaul](https://www.nexusmods.com/skyrimspecialedition/mods/58656)
- [Vokord - Perk Overhaul](https://www.nexusmods.com/skyrimspecialedition/mods/129564)

Using a perk overhaul is recommended, but not required.

### Skill Progression Mods

The plugin is compatible with and recommended for use alongside:

- Experience
- Static Skill Leveling Rewritten

**Game versions**
With commonlib-ng supports SE, AE and VR versions.

### Known Limitations
**Mods adding perks to custom Actor Values**

Perks associated with custom Actor Values outside the vanilla perk trees are not currently recognized by the plugin.

As a result, these perks will not appear in the selection pool.

If possible, use a custom perk system provided by the respective mod instead.

**Custom Skills Framework**

Perks belonging to custom skills added through Custom Skills Framework are not detected by this mod's perk database. As a result, they won't appear in the pool of perks offered by this mod, and learning them won't be blocked by its vanilla perk learning restriction.
If a CSF-based mod uses its own perk points for progression, there should be no conflict. You can learn and upgrade its perks normally.
If a CSF-based mod uses vanilla perk points, you can still spend them to learn or upgrade its perks. However, since you spend a vanilla perk point, RLU will no longer offer you a free perk upgrade in return.

**Changing the Vanilla Perk System**

Roguelike Level Ups completely overhauls the vanilla perk acquisition system. Therefore, other mods that replace or significantly alter the vanilla perk acquisition mechanics may be incompatible.

However, mods that simply add new perks to existing vanilla perk trees or change the number of perk points awarded through vanilla progression systems should work without issues.

Skyrim Skill Uncapper is also supported. Perk availability is determined dynamically by checking the actual in-game conditions required to acquire each perk, rather than relying on hardcoded skill level thresholds. This means that custom skill requirements configured through Uncapper are taken into account when generating the available perk selection pool.

### Other Compatibility Issues

No other compatibility issues are currently known.

However, this does not guarantee compatibility with every Skyrim setup or mod combination.

Bug reports and compatibility reports are welcome!

---

## Bug Reports & Support

If you encounter a bug or unexpected behavior, please report it through:

- GitHub Issues.
- Nexus Mods Bug Reports section.

---

## License
This project is licensed under the GNU General Public License
v3.0 or later (GPL-3.0-or-later).

Copyright (C) 2026 kmktsss

The project uses CommonLibSSE-NG, which is distributed under
GPL-3.0-or-later with applicable exceptions.

For more details see:
[LICENSE](LICENSE) and 
[EXCEPTIONS.md](EXCEPTIONS.md)
[THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)

---

## Credits

- **SKSE Team** — Skyrim Script Extender.
- **alandtse and the CommonLibSSE-NG contributors** — CommonLibSSE-NG.
- **StarkMP** — Prisma UI.
- **Severause** — Magelight UI.
- **nithog** — Oathvein UI.
- **mrowrpurr** — SKSE plugin template and introduction to SKSE plugin development.

Special thanks to everyone contributing to the Skyrim modding community!

---

## Links

- **Nexus Mods Profile:** [ScriptKillThePlayer](https://www.nexusmods.com/profile/ScriptKillThePlayer)
- **Nexus Mods Mod Page:** [Roguelike Level Ups](https://www.nexusmods.com/skyrimspecialedition/mods/203240)
