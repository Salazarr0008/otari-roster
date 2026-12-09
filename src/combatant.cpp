#include "combatant.h"
#include <cstdlib>
#include <iostream> 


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


void Combatant::attack(Combatant* target) {
    // Roll a d20 and add the attackers bonus
    const int die_roll = std::rand() % 20 + 1;
    const int attack_total = die_roll + attack_bonus;

    // Save the targets armor class and name for this attack
    const int target_ac = target->armor_class;
    const std::string target_name = target->get_name();

    // Show the roll, bonus, total, and armor class needed to hit
    std::cout << name << " attacks " << target_name
              << ": rolled " << die_roll << " + " << attack_bonus
              << " = " << attack_total << " vs AC " << target_ac << ": ";

    // A total equal to or higher than the target's AC counts as a hit.
    if (attack_total >= target_ac) {
        // Apply damage first so the output shows the updated HP.
        target->take_damage(damage);
        std::cout << "HIT for " << damage << " damage ("
                  << target_name << " HP: "
                  << target->get_current_hp() << ")\n";
    } else {
        std::cout << "MISS\n";
    }
}


std::string Combatant::get_name() const {
    return name;
}

int Combatant::get_current_hp() const {
    return current_hp;
}

// Return "Hero" or "Monster" so turn logic can identify opponents.
std::string Combatant::get_side() const {
    return side;
}
// Return the initiative score used to sort the roster
int Combatant::get_initiative() const {
    return initiative;
}

