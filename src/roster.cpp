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
