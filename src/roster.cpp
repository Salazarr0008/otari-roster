#include "roster.h"

void sort_by_initiative(Combatant* roster[], int count) {
    // Start with the second combatant 
    for (int i = 1; i < count; ++i) {
        // Save the combatant and start checking to its left
        Combatant* current = roster[i];
        int j = i - 1;

        // Shift lower initiative scores right and ties keep their original order
        while (j >= 0 &&
               roster[j]->get_initiative() < current->get_initiative()) {
            roster[j + 1] = roster[j];
            --j;
        }

        // Insert the saved combatant in the open slot.
        roster[j + 1] = current;
    }
}

int find_by_name(Combatant* roster[], int count, const std::string& name) {
    // Check each combatant for an exact name match
    for (int i = 0; i < count; ++i) {
        if (roster[i]->get_name() == name) {
            return i;
        }
    }

    // The search reached the end without a match
    return -1;
}

void print_roster(Combatant* roster[], int count) {
    // Display each combatant in the rosters current order
    for (int i = 0; i < count; ++i) {
        roster[i]->describe();
    }
}

void run_round(Combatant* roster[], int count) {
    // The roster is already in initiative order
    for (int i = 0; i < count; ++i) {
        if (roster[i]->is_alive()) {
            roster[i]->take_turn(roster, count);
        }
    }
}


bool combat_over(Combatant* roster[], int count) {
    bool hero_alive = false;
    bool monster_alive = false;

    for (int i = 0; i < count; ++i) {
        if (roster[i]->is_alive()) {
            if (roster[i]->get_side() == "Hero") {
                hero_alive = true;
            } else if (roster[i]->get_side() == "Monster") {
                monster_alive = true;
            }
        }
    }

    // Combat is over when either side has no living combatants
    return !hero_alive || !monster_alive;
}
