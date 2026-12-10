# Changelog

## Project changes

- Added the project scope and analysis for the Otari Roster.

- Added the class diagram and ten flowcharts

- Added the combatant class decleration and constructor

- Added the Combatant destructor

- Added is_alive to check whether a combatant has HP remaning.

- Added take_damage to subtract damage and keep hp from dropping below zero.

- Added roll_initiative to roll a d20 and add the perception modifier.

- Added combatants attacks to check for a hit, apply flat damage, and print the result

- Added get_name to return the combatants name.

- Added get_current_hp to return a combatants remaining HP

- Added the Hero class declaration and a constructor that passes starting stats to Combatant

- Added get_side so combatants can identify opponents.

- Added Hero take_turn logic to attack the living monster with the lowest current HP

- Added Hero::describe() to display the heros name, current and maximun HP, and armor class

- Added the Monster class declaration and a constructor that passes starting stats to combatant

- Added Monster turn logic to attack the first living hero in roster order.

- Added Monster::describe() to display the monsters name, current and maximum HP, and armor class

- Added get_initiative so the roster can be sorted by initiative

- Added insertion sort to order combatants from highest to lowest initiative while keeping original roster order for ties

- Added find_by_name to search the roster for an exact name match

- Added print_roster to display each combatant in initiative order

- Added run_round to give each living combatant one turn in initiative order

- Added combat_over to detect when either side has no living combatants

- Added the roster menu, numbered combat rounds, and winner announcements

- Added both GDB sessions in gdb_log.md
