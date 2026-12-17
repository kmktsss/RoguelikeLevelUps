# Roguelike Level Ups
**A roguelike-inspired perk progression system for Skyrim.**
![A roguelike-inspired perk progression system for Skyrim.](screenshots/main.png)


Roguelike Level Ups is an SKSE plugin built using [CommonLibSSE-NG](https://github.com/CharmedBaryon/CommonLibSSE-NG) that completely changes how perks are acquired in Skyrim.

Instead of manually selecting perks from the vanilla perk trees, the mod presents you with a selection of four randomly generated perks whenever you have unspent perk points.

Choose your perks, adapt your build, and embrace the randomness!

The plugin also features a customizable, collapsible selection interface, additional perk tree information for build planning, and support for multiple languages.

**Supported game versions:**
- Skyrim Special Edition 1.5.97:  tested with a large modlist (1,300+ mods); no issues found.
- Skyrim Anniversary Edition 1.6.x and 1.7.x:   tested on 1.6.1170 and 1.7.104.0 Steam ver.; no issues found. Testing was not performed with a large modlist.
- Skyrim VR:   not tested; but should work.
- Other runtime versions: Not tested. Compatibility with other versions, including GOG, is unknown BUT MOST LIKELY the plugin may work partially or not at all and crash your game. See [Compatibility](#-compatibility) for more information.

---

## Screenshots

**Vanilla perk selection is disabled while the mod is active.**

![Vanilla perk selection blocked](screenshots/1.png)

**The main interface displaying four randomly generated perk choices.**

![Random perk selection interface](screenshots/2.png)

**Minimized interface displaying the hotkey used to toggle it and the number of unspent perk points.**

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

---

## Requirements

- [SKSE64](https://skse.silverlock.org/)
- [Address Library for SKSE Plugins](https://www.nexusmods.com/skyrimspecialedition/mods/32444)
- [Prisma UI - Next-Gen Web UI Framework](https://www.nexusmods.com/skyrimspecialedition/mods/148718)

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

### 1. Perk Tree Initialization

When the game starts, the plugin scans the vanilla Actor Values and collects the available perk trees.

These include:

- Alteration
- Conjuration
- Destruction
- Illusion
- Restoration
- Enchanting
- Smithing
- Heavy Armor
- Block
- Two-Handed
- One-Handed
- Archery
- Light Armor
- Sneak
- Lockpicking
- Pickpocket
- Speech
- Alchemy

### 2. Random Seed Generation

When starting a new game, the plugin generates a random seed and associates it with the current save.

This seed is used by the plugin's pseudorandom number generator (PRNG) to determine perk selections.

### 3. Perk Selection

Whenever you have unspent perk points, the plugin automatically opens its selection interface when you close the vanilla perk menu or load a save.

Four perks are pseudorandomly selected from the pool of perks currently available to your character.

After each generation, the internal seed is updated.

### 4. Save/Load Persistence

The current random seed is stored in the save file.

When loading a save:
- If a previously stored seed exists, it is restored and reused.
- If no seed is found, a new random seed is generated.

This ensures that reloading a save after a level-up does not automatically produce a completely different random sequence of selections.

**Important:** The seed does not store specific perk selections. Instead, it reproduces the pseudorandom numbers used during generation.

The actual perk pool is dynamically determined by your character's current progression.

This means that if your character's skills or available perks change between saves, the same pseudorandom indices may correspond to different perks.

### 5. Randomization Distribution

Both the random and pseudorandom number generators used by the plugin are designed to provide an approximately uniform distribution.

There are no intentional preferences or weighting towards specific perk trees or individual perks.

For potential limitations and edge cases, see [Compatibility](#-compatibility).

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


### Known Limitations

**Game versions**
The plugin hooks directly into the vanilla perk acquisition function using a runtime-specific address. Since this address may differ between Skyrim runtime versions, compatibility with versions other than 1.5.97 (SE), 1.6.x/1.7.x (AE Steam) and VR is not guaranteed.

On unsupported or untested runtime versions, this may cause the game to crash on startup or prevent the plugin from properly intercepting and disabling the vanilla perk acquisition process, resulting in some of the plugin's functionality being unavailable.

Support for additional runtime versions may be added in the future, depending on community demand.

**Mods adding perks to custom Actor Values**

Perks associated with custom Actor Values outside the vanilla perk trees are not currently recognized by the plugin.

As a result, these perks will not appear in the selection pool.

If possible, use a custom perk system provided by the respective mod instead.

**Custom Skills Framework**

Perks belonging to custom skills implemented through Custom Skills Framework are not supported by the plugin's current perk scanning system.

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

**Important:** When reporting issues, please attach `RoguelikeLevelUps.log`.

The log file is generated alongside other SKSE plugin logs, usually located in:

`Documents/My Games/Skyrim Special Edition/SKSE/`

Please include the following information in your report:

- Skyrim runtime version
- SKSE version
- Roguelike Level Ups version
- Relevant crash logs (if applicable)
- Steps to reproduce the issue
- Other potentially related mods

Detailed bug reports make troubleshooting much easier!

---

## License

This project is licensed under the MIT License.

See the [LICENSE](LICENSE) file for details.

---

## Credits

- **SKSE Team** — Skyrim Script Extender.
- **alandtse and the CommonLibSSE-NG contributors** — CommonLibSSE-NG.
- **StarkMP** — Prisma UI.
- **mrowrpurr** — SKSE plugin template and introduction to SKSE plugin development.

Special thanks to everyone contributing to the Skyrim modding community!

---

## Links

- **Nexus Mods Profile:** [ScriptKillThePlayer](https://www.nexusmods.com/profile/ScriptKillThePlayer)
- **Nexus Mods Mod Page:** [Roguelike Level Ups](https://www.nexusmods.com/skyrimspecialedition/mods/203240)
