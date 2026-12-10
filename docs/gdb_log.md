# GDB Log

## Session 1: Identifying Hero and Monster types in GDB

I started GDB with gdb ./build/otari_roster, set a breakpoint in
print_roster(), and chose menu option 1 to reach it.


(gdb) set print object on
(gdb) break print_roster
(gdb) run
Choice: 1
Breakpoint 1, print_roster (...) at /home/ubuntu/otari-roster/src/roster.cpp:36
(gdb) print *roster[0]
$1 = (Monster) {... name = "Giant Spider", ... current_hp = 16, ... initiative = 24 ...}
(gdb) print *roster[1]
$2 = (Hero) {... name = "Valeros", ... current_hp = 24, ... initiative = 18 ...}


The output is shortened to show the relevant fields. Both roster entries
are Combatant pointers and GDB displayed the actual object types which are
Giant Spider a Monster and Valeros a Hero.

## Session 2: Tracking HP changes with a GDB watchpoint

I started GDB with gdb ./build/otari_roster, set a breakpoint in
Combatant::take_damage(), and chose menu option 2 to run one round.

(gdb) break Combatant::take_damage
(gdb) run
Choice: 2
Breakpoint 1, Combatant::take_damage (..., amount=8) at combatant.cpp:29
(gdb) print current_hp
$1 = 7
(gdb) watch current_hp
Hardware watchpoint 2: current_hp
(gdb) continue
Old value = 7
New value = -1
(gdb) continue
Old value = -1
New value = 0

This is a section of the GDB output. The
combatant started with 7 HP and took 8 damage.
The watchpoint showed HP drop to -1, then change to 0.
This confirmed that take_damage() keeps final HP at or above zero.


