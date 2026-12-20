# Bastion Siege

**A 2D medieval tower-defense game built with C++17 and SFML 3.1.0.**

Developed as a three-person Object-Oriented Programming project at Habib University (CS224, Fall 2026). Bastion Siege combines strategic tower placement, branching upgrades, wave-based combat, and resource management in a complete desktop game.

**[Gameplay](#gameplay) · [Engineering](#engineering) · [Build & run](#build--run) · [Team](#team) · [Asset credits](#asset-credits)**

## The campaign

| Green Valley | Stone Pass |
| :---: | :---: |
| <img src="assets/green-valley.png" alt="Green Valley map artwork" width="420"> | <img src="assets/stone-pass.png" alt="Stone Pass map artwork" width="420"> |
| 8 build platforms | 10 build platforms |

Defend the castle across four waves in each level. Defeat Green Valley's boss to unlock Stone Pass for the current game session. A living boss reaching the castle ends the level.

## Gameplay

| Tower | Role |
| :--- | :--- |
| <img src="assets/shop-archer.png" alt="Archer" width="48"> **Archer** | Precision attacks |
| <img src="assets/shop-cannon.png" alt="Cannon" width="48"> **Cannon** | Area-of-effect damage |
| <img src="assets/shop-frost.png" alt="Frost" width="48"> **Frost** | Crowd control and slowing enemies |

- Build, upgrade, repair and sell towers while managing gold and castle lives.
- Cycle targeting modes and specialize towers through branching upgrades.
- Face distinct enemy types and boss encounters across both maps.
- Retry failed waves using start-of-wave snapshots, restoring resources and score. Each level attempt allows three wave retries.
- Track high scores, with the five best victorious runs saved per map.

## Engineering

The game applies object-oriented design to real-time gameplay, explicit ownership, and separation of game logic from rendering.

| Component | Design |
| :--- | :--- |
| GameState | State pattern for menus, level selection, gameplay, and other screens; transitions are deferred until callbacks return. |
| TowerFactory | Simple Factory selects the concrete tower subclass at successful placement. |
| Game / Level | Composition: Game owns Player by value; Level contains its Path. |
| TowerManager | Aggregates occupied BuildSpot objects owned by Level; manages tower ownership and removal. |
| Projectile / Enemy | Non-owning association; PlayState clears references to enemies before deleting them. |
| Assets / Audio | Centralized resource loading and configurable music and sound effects. |

The project uses manual memory management and fixed-capacity arrays in line with the course's C++ constraints. The manager respects the active map's build-platform count. Cannon and Frost impact effects stop depending on the target after contact.

### Repository structure

| Directory | Purpose |
| :--- | :--- |
| [cpp/](cpp/) | Core game implementations |
| [hpp/](hpp/) | Class interfaces and constants |
| [gui/](gui/) | Screen rendering and tower information panels |
| [assets/](assets/) | Maps, sprites, audio, fonts and other resources |

## Build & run

**Environment:** Windows, MSYS2 UCRT64, GCC 16.2.0, SFML 3.1.0.

Clone the repository and open an MSYS2 UCRT64 terminal in the project directory with GCC and SFML installed.

~~~bash
git clone https://github.com/Muhammad57/Bastion-Siege.git
cd Bastion-Siege
g++ -std=c++17 -Wall -Wextra -Ihpp -Igui cpp/*.cpp gui/*.cpp -o "$TEMP/BastionSiege.exe" -lsfml-audio -lsfml-graphics -lsfml-window -lsfml-system
"$TEMP/BastionSiege.exe"
~~~

Run the executable from the project directory so it can load the assets. The original build was developed for the Windows UCRT64 environment.

### Controls

| Action | Control |
| :--- | :--- |
| Place a tower | Choose a tower, then click a free platform |
| Inspect, repair or sell | Click a placed tower |
| Cycle targeting mode | T (selected tower) |
| Start wave | Start Wave button / Enter |
| Pause / resume | P |
| Retry wave | R while paused or defeated, if a retry remains |
| Retry level | N after defeat |
| Open upgrades | U during unpaused play with a tower selected |
| Select upgrade branch | Left / Right, then Enter |
| Back | Esc closes an upgrade or pause Options overlay first; otherwise returns to menu |

### Scoring

10 points per eligible regular kill, 100 per boss kill, 100 per wave cleared, 10 per remaining life, one per unspent gold, and 250 for victory. Summoned Goblins award no kill points. Retries restore the pre-wave score; each level begins with a fresh score. Defeat displays the final score, but only victories qualify for high scores.

## Team

| Contributor | GitHub |
| :--- | :--- |
| Muhammad Al Kindi | [@Muhammad57](https://github.com/Muhammad57) |
| Muhammad Asif | [@Kakaman-Kakaman](https://github.com/Kakaman-Kakaman) |
| Wasay Ali | [@Wasay-Ali-99](https://github.com/Wasay-Ali-99) |

Habib University · CS224 Object-Oriented Programming · Fall 2026 · Section L7, Group 13. The original project history is preserved in this portfolio copy.

## Asset credits

Third-party artwork, audio and fonts retain their respective creators' rights and license terms. The following attributions are carried over from the original project documentation.

### UI and Maps

- [Cartoon Castle 1](https://www.gameassetdeals.com/asset/273100/background-cartoon-castle-1) - Dreamly Studios (Main Menu background, watermarked preview)
- [Medieval Game Interface](https://craftpix.net/product/medieval-game-interface/) - CraftPix (GUI)
- [Medieval Game Button Pack](https://opengameart.org/content/medieval-game-button-pack) - pzUH (CC0, wood textures)
- [2D Tower Defense Tile Set](https://craftpix.net/product/2d-tower-defense-tile-set-for-strategy-games/) - CraftPix (Maps)
- [Hexagon Pack](https://opengameart.org/content/hexagon-pack-310x) - Kenney (CC0, castles and walls)
- [Blue Castle Top Down](https://opengameart.org/content/blue-castle-top-down) - Destron (CC0, castle doors)
- [Handpainted Stone Way Texture](https://opengameart.org/content/handpainted-stone-way-texture) - MELLE (CC0, terrain)
- [Cartoon Trees](https://opengameart.org/content/cartoon-trees) - Belohlavek (CC0, trees)

### Towers and Characters

- [Tower Defense 2D Game Kit](https://craftpix.net/product/tower-defense-2d-game-kit/) - CraftPix (Towers)
- [Free Top-Down Goblin](https://craftpix.net/freebies/free-top-down-goblin-character-sprite/) - CraftPix (Goblin)
- [Orc, Ogre and Goblin Chibi](https://craftpix.net/freebies/free-orc-ogre-and-goblin-chibi-2d-game-sprites/) - CraftPix (Orc and Orc Warlord)
- [Animated Fantasy Character](https://opengameart.org/content/free-animated-fantasy-character-vector-2d) - rgsdev ([CC BY 4.0](https://creativecommons.org/licenses/by/4.0/), Shadow Runner and Shield Bearer, adapted)
- [Shield Game Item](https://opengameart.org/content/shield-game-item) - bevouliin.com (CC0, shield)
- [Wizard Character](https://opengameart.org/content/wizard-characteranimated) - ruberboy (CC0, Summoner)
- [Dark Knight Character Sprites](https://opengameart.org/content/dark-knight-2d-character-sprites) - comphonia (CC0, Shadow Commander)
- [Viking Archer Tower](https://opengameart.org/content/viking-archer-tower-low-poly) - City Building Game Art (CC0, arrow and archived tower sprites)
- [Fantasy Guard & Magic Towers](https://craftpix.net/freebies/free-fantasy-guard-magic-towers-pack-for-defense-games/) - CraftPix (Archived tower sprites)
- [Cannon](https://opengameart.org/content/cannon) - Jordan Irwin (AntumDeluge), based on [hatalar205](https://openclipart.org/detail/170842) ([CC BY 3.0](https://creativecommons.org/licenses/by/3.0/), archived cannon sprite, adapted)

### Projectiles and Effects

- [Cannonball](https://opengameart.org/content/cannonball) - Flixberry Entertainment (CC0, projectile)
- [Pure Projectile - Magic Effect](https://opengameart.org/content/pure-projectile-magic-effect) - Cethiel (CC0, combat effects)
- [More Explosions](https://opengameart.org/content/more-explosions) - StumpyStrust (CC0, explosion effects)
- [Spell Effects](https://opengameart.org/content/spell-effects-by-starsteelgaming) - StarsteelGaming (CC0, Frost projectile)

### Audio

- [RPG SFX](https://opengameart.org/content/80-cc0-rpg-sfx) - rubberduck (CC0, sound effects)
- [Breaking and Hit SFX](https://opengameart.org/content/75-cc0-breaking-falling-hit-sfx) - rubberduck (CC0, sound effects)
- [Creature SFX](https://opengameart.org/content/80-cc0-creature-sfx) - rubberduck (CC0, sound effects)
- [Fantasy Orchestral Theme](https://opengameart.org/content/fantasy-orchestral-theme) - Joth (CC0, music)
- [Epic Orchestral Fantasy Theme](https://opengameart.org/content/epic-orchestral-fantasy-theme) - Markus Lindner ([CC BY 4.0](https://creativecommons.org/licenses/by/4.0/), music, converted and excerpted)

### Fonts

- [Cinzel Decorative](https://fonts.google.com/specimen/Cinzel+Decorative) - Natanael Gama (SIL OFL 1.1)
- [Almendra](https://fonts.google.com/specimen/Almendra) - Ana Sanfelippo (SIL OFL 1.1)
