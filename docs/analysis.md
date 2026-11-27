# Analysis 


## Classes & Data

### Combatant 

Combatant is the abstract base class for the heroes and monsters. It stores the information they share like: name, side, max_hp, current_hp, armor_class, attack_bonus, damage, initiative_modifier, initiative


### Hero & Monster 


Hero & Monster inherit the shared data from the Combatant base class. They do not add any data members of their own.



## Roster stats 

I chose one attack for each combatant. I copied their HP, AC, Perception modifier, Attack Bonus, and strike damage dice and bonus from their respective sources. I used strike damage dice and bonus to calculate flat damage with the provided formula.

| Name | Type | Max HP | AC | Primary Strike | Perception | Flat damage | Source |


| Valeros        | Hero    | 24 | 18 | Longsword +9, 1d8+4   | +5 | 8 | Pregen Fighter |
| Merisiel       | Hero    | 15 | 18 | Rapier +7, 1d6+4      | +7 | 7 | Pregen Rogue |
| Giant Spider   | Monster | 16 | 17 | Fangs +9, 1d6+2       | +7 | 5 | Game Masters Guide, page 78 |
| Giant Rat      | Monster | 8  | 15 | Jaws +7, 1d6+1        | +5 | 4 | Game Masters Guide, page 74 |
| Kobold Warrior | Monster | 7  | 16 | Melee spear +3, 1d6+1 | +3 | 4 | Game Masters Guide, page 71 |


## Flat Damage Conversion 

The formula for this is 'damage = ( N * (M + 1 )) /2 + B' Where N is the number of damage dice, M is the number of sides of each dice, and B is the damage bonus. The divison uses integers so any fraction will get truncated and fall off. 

- Valeros (1 * (8 + 1)) / 2 + 4 = 8
- Merisiel (1 * (6 + 1)) / 2 + 4 = 7
- Giant Spider (1 * (6 + 1)) / 2 + 2 = 5
- Giant Rat (1 * (6 + 1)) / 2 + 1 = 4
- Kobold Warrior (1 * (6 + 1)) / 2 + 1 = 4



### Combatant

| Function | Return type | Parameters | Purpose |

| Constructor    | None | const std::string& name, const std::string& side, int max_hp, int armor_class, int attack_bonus, int damage, int initiative_modifier | Initializes shared combatant data and sets current HP to maximum HP |

| take_turn      | void        | Combatant* roster[], int count | Performs a combatant turn. Pure virtual. Derived classes provide the behavior |
| describe       | void        | None       | Displays combatant information. Pure virtual. Derived classes provide the behavior |
| Destructor     | None        | None       | Allows safe deletion through a Combatant pointer. Virtual |
| is_alive       | bool        | None       | Returns whether current HP is above zero |
| take_damage    | void        | int amount | Subtracts damage from current HP, stopping at zero |
| roll_initiative| void        | None       | Rolls a d20 and adds the Perception modifier |
| attack         | void        | Combatant* target | Rolls to hit the target and applies flat damage on a hit |
| get_name       | std::string | None       | Returns the combatant name |
| get_side       | std::string | None       | Returns whether the combatant is a hero or monster |
| get_initiative | int         | None       | Returns the initiative result |
| get_current_hp | int         | None       | Returns current HP |



## Monster

| Function | Return type | Parameters | Purpose |

| Constructor | None | Name, maximum HP, AC, attack bonus, flat damage, Perception modifier | Initializes a Monster using shared Combatant data |
| take_turn   | void | Combatant* roster[], int count | Attacks the first living hero in roster order. Overrides the base function |
| describe    | void | None | Displays the monster name, its current and maximum HP, and AC. Overrides the base function |



## Hero

| Function | Return type | Parameters | Purpose |

| Constructor | None | Name, maximum HP, AC, attack bonus , flat damage, Perception modifier | Initializes a Hero using shared Combatant data |
| take_turn   | void | Combatant* roster[], int count | Attacks the  living monster with the lowest current HP. Overrides the base function |
| describe    | void | None | Displays the Hero name, current and maximum HP, and AC. Overrides the base function |



### Free Functions

| Function | Return type | Parameters | Purpose |

| sort_by_initiative | void | Combatant* roster[], int count | Sorts the roster by descending initiative and keeps tied combatants in roster order |
| find_by_name| int| Combatant* roster[], int count, const std::string& name | Searches for an exact name and returns its index, or -1 if it is not found |
| run_round   | void | Combatant* roster[], int count | Gives each living combatant one turn in initiative order |
| combat_over | bool | Combatant* roster[], int count | Returns true when one side has no living combatants |
| print_roster| void | Combatant* roster[], int count | Calls describe on every combatant through its base-class pointer |
| main        | int  | None                           | Builds the roster, runs the menu, deletes the combatants before exiting

### Sort and search reasoning 

I chose Insertion sort for initiative order. The Roster will have a low amount of combatant, so insertion sort is a viable option and will not hinder the program. Its worst case is n(n - 1) / 2 comparisons. This option is stable becasue if two combatants have the same initiative, they stay in the order they were listed in the roster.

I chose linear search for names becasue it will check each name in the roster. This is important becasue the roster will be in initiative order not sorted by name. Its worst case is n comparisons.
