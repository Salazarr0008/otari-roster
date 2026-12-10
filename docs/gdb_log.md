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




