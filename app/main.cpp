#include <string>
#include <iostream>
#include <cstdlib>
#include "hero.h"
#include "monster.h"
#include "roster.h"

int main() {
    std::srand(1437);
    const int count = 5;
    // Constructor order: name, HP, AC, attack bonus, damage, Perception.
    Combatant* roster[count] = {
        new Hero("Valeros", 24, 18, 9, 8, 5),
        new Hero("Merisiel", 15, 18, 7, 7, 7),
        new Monster("Giant Spider", 16, 17, 9, 5, 7),
        new Monster("Giant Rat", 8, 15, 7, 4, 5),
        new Monster("Kobold Warrior", 7, 16, 3, 4, 3)
    };
    // Roll initiative once before the menu so turn order stays fixed
    for (int i = 0; i < count; ++i) {
        roster[i]->roll_initiative();
    }
    sort_by_initiative(roster, count);
    
    int round_number = 1;
    std::string choice;
    while (true) {
        std::cout << "\n1. Show roster\n"
                  << "2. Run one round\n"
                  << "3. Find a combatant by name\n"
                  << "4. Quit\n"
                  << "Choice: ";

        if (!std::getline(std::cin, choice) || choice == "4") {
            break;
        }

        if (choice == "1") {
            print_roster(roster, count);
        } else if (choice == "2") {
            // Block additional rounds once either side has been defeated
            if (combat_over(roster, count)) {
                std::cout << "Combat is already over.\n";
                continue;
            }

            std::cout << "Round " << round_number << '\n';
            run_round(roster, count);
            ++round_number;

            if (combat_over(roster, count)) {
                // Check whether any hero survived to determine the winner
                bool hero_survived = false;
                for (int i = 0; i < count; ++i) {
                    if (roster[i]->is_alive() && roster[i]->get_side() == "Hero") {
                        hero_survived = true;
                        break;
                    }
                }

                if (hero_survived) {
                    std::cout << "Heroes win!\n";
                } else {
                    std::cout << "Monsters win!\n";
                }
            }
        } else if (choice == "3") {
            std::cout << "Enter the exact name: ";
            std::string name;
            if (!std::getline(std::cin, name)) {
                break;
            }

            int index = find_by_name(roster, count, name);
            if (index == -1) {
                std::cout << "Combatant not found.\n";
            } else {
                roster[index]->describe();
            }
        } else {
            std::cout << "Invalid choice. Enter 1, 2, 3, 4.\n";
        }
    }

    // Free each combatant after leaving the menu.
    for (int i = 0; i < count; ++i) {
        delete roster[i];
    }

    return 0;
}
