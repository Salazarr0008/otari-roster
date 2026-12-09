#include "monster.h"

// Pass the starting stats to Combatant and set the side to "Monster"
Monster::Monster(const std::string& name, int max_hp, int armor_class,
                 int attack_bonus, int damage, int initiative_modifier)
    : Combatant(name, "Monster", max_hp, armor_class,
                attack_bonus, damage, initiative_modifier) {
}
