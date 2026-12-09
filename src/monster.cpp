#include "monster.h"
#include <iostream>


// Pass the starting stats to Combatant and set the side to "Monster"
Monster::Monster(const std::string& name, int max_hp, int armor_class,
                 int attack_bonus, int damage, int initiative_modifier)
    : Combatant(name, "Monster", max_hp, armor_class,
                attack_bonus, damage, initiative_modifier) {
}




void Monster::take_turn(Combatant* roster[], int count) {
    // Check each combatant in roster order
    for (int i = 0; i < count; ++i) {
        Combatant* candidate = roster[i];

        if (candidate->get_side() == "Hero" && candidate->is_alive()) {
           // Attack the first living hero and end the monster's turn.
           attack(candidate);
           return;
        }
    }
}

void Monster::describe() {
    std::cout << name << " (Monster) HP: "
              << current_hp << "/" << max_hp
              << ", AC: " << armor_class << '\n';
}
