# Bastion Siege

Bastion Siege is a C++17/SFML 3.1.0 tower-defence game for casual strategy
players. Build and upgrade Archer, Cannon and Frost towers to defend the castle
through four waves in each level. Clear Green Valley, including its boss, to
unlock Stone Pass for the current game session. If a living boss reaches the
castle, you lose the level.

CS224 Fall 2026, Section L7, Group 13. Team members are Muhammad Al Kindi,
Muhammad Asif and Wasay Ali.

Open an MSYS2 UCRT64 terminal in the project folder with GCC 16.2.0 and SFML 3.1.0 installed. Build and run from that folder:

~~~sh
g++ -std=c++17 -Wall -Wextra -Ihpp -Igui cpp/*.cpp gui/*.cpp -o "$TEMP/BastionSiege.exe" -lsfml-audio -lsfml-graphics -lsfml-window -lsfml-system
"$TEMP/BastionSiege.exe"
~~~

Choose Archer, Cannon or Frost, then click a free platform. Click a placed tower
to inspect, upgrade, repair or sell it. Press T with a tower selected to cycle its
targeting mode. Use Start Wave or Enter to begin.
Press P to pause or resume an in-progress wave. When paused or defeated, press R
to restore the start-of-wave snapshot and return to the build phase if a retry
is available. Each level attempt has three wave retries. Press N after defeat
to retry the level. With a tower selected, press U during unpaused play to open
upgrades. Use Left or Right to select a branch, and Enter to confirm. In gameplay,
Esc closes the upgrade or pause Options overlay first. Otherwise it returns to
the menu.

The released game calculates the score as follows. Add 10 points per eligible
regular kill, 100 per boss kill, 100 per wave cleared, 10 per remaining life, one
per unspent gold, and 250 for victory. Summoned Goblins award no kill points.
Restarting a wave restores the player's pre-wave snapshot, including score.
Each level starts a fresh score. Defeat shows the final score. Only victories
qualify for the top five scores per map, available through High Scores on the
main menu.

Headers are in hpp/, implementations in cpp/, GUI drawing in gui/, and game
resources in assets/.

## Game design

- **Composition:** Game contains one Player by value. Game owns the Player and
  destroys it when Game is destroyed. A level likewise contains its own Path.
- **Aggregation:** TowerManager groups the occupied BuildSpot objects, which
  belong to Level. It clears the links when it removes a tower. The platforms
  remain until Game destroys the level after its play screen. The manager uses
  the loaded level's eight or ten active pads as its limit and keeps twelve slots.
- **Association:** A Projectile can refer to one Enemy without owning it.
  PlayState clears projectiles that still target an enemy before deleting it.
  Cannon and Frost impact effects stop depending on the target after contact.

The **State pattern** lets Game pass input, updates and drawing through
GameState to the current screen. Requests are applied after the callback
returns, so a screen isn't destroyed while handling input. The **Simple
Factory** in TowerFactory chooses which tower subclass to construct when a
placement succeeds. TowerManager takes ownership and handles later removal.
Level constructs its Path from the first validated waypoint. Assets loads from
`assets/` by default and can load from another directory. Audio starts with
music and effects fallback volumes of 35 and 75 before applying saved settings.

## Resources

### UI and Maps

- [Cartoon Castle 1](https://www.gameassetdeals.com/asset/273100/background-cartoon-castle-1) — Dreamly Studios (Main Menu background, watermarked preview)
- [Medieval Game Interface](https://craftpix.net/product/medieval-game-interface/) — CraftPix (GUI)
- [Medieval Game Button Pack](https://opengameart.org/content/medieval-game-button-pack) — pzUH (CC0, wood textures)
- [2D Tower Defense Tile Set](https://craftpix.net/product/2d-tower-defense-tile-set-for-strategy-games/) — CraftPix (Maps)
- [Hexagon Pack](https://opengameart.org/content/hexagon-pack-310x) — Kenney (CC0, castles and walls)
- [Blue Castle Top Down](https://opengameart.org/content/blue-castle-top-down) — Destron (CC0, castle doors)
- [Handpainted Stone Way Texture](https://opengameart.org/content/handpainted-stone-way-texture) — MELLE (CC0, terrain)
- [Cartoon Trees](https://opengameart.org/content/cartoon-trees) — Belohlavek (CC0, trees)

### Towers and Characters

- [Tower Defense 2D Game Kit](https://craftpix.net/product/tower-defense-2d-game-kit/) — CraftPix (Towers)
- [Free Top-Down Goblin](https://craftpix.net/freebies/free-top-down-goblin-character-sprite/) — CraftPix (Goblin)
- [Orc, Ogre and Goblin Chibi](https://craftpix.net/freebies/free-orc-ogre-and-goblin-chibi-2d-game-sprites/) — CraftPix (Orc and Orc Warlord)
- [Animated Fantasy Character](https://opengameart.org/content/free-animated-fantasy-character-vector-2d) — rgsdev ([CC BY 4.0](https://creativecommons.org/licenses/by/4.0/), Shadow Runner and Shield Bearer, adapted)
- [Shield Game Item](https://opengameart.org/content/shield-game-item) — bevouliin.com (CC0, shield)
- [Wizard Character](https://opengameart.org/content/wizard-characteranimated) — ruberboy (CC0, Summoner)
- [Dark Knight Character Sprites](https://opengameart.org/content/dark-knight-2d-character-sprites) — comphonia (CC0, Shadow Commander)
- [Viking Archer Tower](https://opengameart.org/content/viking-archer-tower-low-poly) — City Building Game Art (CC0, arrow and archived tower sprites)
- [Fantasy Guard & Magic Towers](https://craftpix.net/freebies/free-fantasy-guard-magic-towers-pack-for-defense-games/) — CraftPix (Archived tower sprites)
- [Cannon](https://opengameart.org/content/cannon) — Jordan Irwin (AntumDeluge), based on [hatalar205](https://openclipart.org/detail/170842) ([CC BY 3.0](https://creativecommons.org/licenses/by/3.0/), archived cannon sprite, adapted)

### Projectiles and Effects

- [Cannonball](https://opengameart.org/content/cannonball) — Flixberry Entertainment (CC0, projectile)
- [Pure Projectile - Magic Effect](https://opengameart.org/content/pure-projectile-magic-effect) — Cethiel (CC0, combat effects)
- [More Explosions](https://opengameart.org/content/more-explosions) — StumpyStrust (CC0, explosion effects)
- [Spell Effects](https://opengameart.org/content/spell-effects-by-starsteelgaming) — StarsteelGaming (CC0, Frost projectile)

### Audio

- [RPG SFX](https://opengameart.org/content/80-cc0-rpg-sfx) — rubberduck (CC0, sound effects)
- [Breaking and Hit SFX](https://opengameart.org/content/75-cc0-breaking-falling-hit-sfx) — rubberduck (CC0, sound effects)
- [Creature SFX](https://opengameart.org/content/80-cc0-creature-sfx) — rubberduck (CC0, sound effects)
- [Fantasy Orchestral Theme](https://opengameart.org/content/fantasy-orchestral-theme) — Joth (CC0, music)
- [Epic Orchestral Fantasy Theme](https://opengameart.org/content/epic-orchestral-fantasy-theme) — Markus Lindner ([CC BY 4.0](https://creativecommons.org/licenses/by/4.0/), music, converted and excerpted)

### Fonts

- [Cinzel Decorative](https://fonts.google.com/specimen/Cinzel+Decorative) — Natanael Gama (SIL OFL 1.1)
- [Almendra](https://fonts.google.com/specimen/Almendra) — Ana Sanfelippo (SIL OFL 1.1)