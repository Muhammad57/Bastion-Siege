# Bastion Siege

C++17 tower defence with SFML 3.1.0. Start in Green Valley and defeat its boss
to unlock Stone Pass for the current session. Each campaign has four waves.

Open the MSYS2 UCRT64 terminal and run:

~~~sh
cd /c/uni/SEM3/OOP/section-L7-group-13
g++ -std=c++17 -Wall -Wextra -Ihpp -Igui cpp/*.cpp gui/*.cpp -o "$TEMP/BastionSiege.exe" -lsfml-graphics -lsfml-window -lsfml-system
"$TEMP/BastionSiege.exe"
~~~

Choose Archer, Cannon or Frost, then click a free platform. Click a placed tower
to inspect, upgrade, repair or sell it. Press T with a tower selected to cycle its
targeting mode. Use Start Wave or Enter to begin.
Press P to pause, R to restart the wave while paused or after defeat, and N after
defeat to retry the level. Wave restarts restore the wave's starting resources
and layout, with three restarts per level attempt. Esc returns to the menu.

On Level Select, F1 selects Campaign, F2 selects the two-wave demo, and F4
selects the enemy trial. Test modes do not advance the campaign.

Headers are in hpp/, implementations in cpp/, GUI drawing in gui/, and approved
graphics and fonts in assets/.
