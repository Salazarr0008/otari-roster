#include "hero.h"
#include <iostream>


Hero::Hero(const std::string& name, int max_hp, int armor_class,
           int attack_bonus, int damage, int initiative_modifier)
    : Combatant(name, "Hero", max_hp, armor_class,
                attack_bonus, damage, initiative_modifier) {
}

void Hero::take_turn(Combatant* roster[], int count) {
    // Start without a target and track the weakest living monster
    Combatant* target = nullptr;

    for (int i = 0; i < count; ++i) {
        Combatant* candidate = roster[i];
        // Select the first eligible monster and replace it only if another has less HP
        if (candidate->get_side() == "Monster" && candidate->is_alive()) {
            if (target == nullptr ||
                candidate->get_current_hp() < target->get_current_hp()) {
                target = candidate;
            }
        }
    }
    // Wait until the whole roster has been checked before attacking
    if (target != nullptr) {
        attack(target);
    }
}

void Hero::describe() {
    std::cout << name << " (Hero) HP: "
              << current_hp << "/" << max_hp
              << ", AC: " << armor_class << '\n';
}



