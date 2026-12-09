#include "combatant.h"
#include <cstdlib>



Combatant::Combatant(const std::string& name, const std::string& side,
                     int max_hp, int armor_class, int attack_bonus,
                     int damage, int initiative_modifier)
    : name(name),
      side(side),
      max_hp(max_hp),
      current_hp(max_hp),
      armor_class(armor_class),
      attack_bonus(attack_bonus),
      damage(damage),
      initiative_modifier(initiative_modifier),
      initiative(0) {}

Combatant::~Combatant() = default;

bool Combatant::is_alive() const {
    return current_hp > 0;
}



void Combatant::take_damage(int amount) {
    // Only applies damage when the amount is positive.
    if (amount > 0) {
        // Subtracts the damage from the combatants current HP.
        current_hp -= amount;
        // Keeps HP at zero even if the damage would drop it below zero.
        if (current_hp < 0) {
            current_hp = 0;
        }
    }
}

void Combatant::roll_initiative() {
    // Roll a d20 dice to get a number from 1 to 20.
    int roll = std::rand() % 20 + 1;
    // Adds the perception modifier and stores the total as initiative
    initiative = roll + initiative_modifier;
}



