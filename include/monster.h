#ifndef MONSTER_H
#define MONSTER_H

#include "combatant.h"

class Monster : public Combatant {
public:
    Monster(const std::string& name, int max_hp, int armor_class,
            int attack_bonus, int damage, int initiative_modifier);
    // Attack the first living hero in roster order
    void take_turn(Combatant* roster[], int count) override;
    // Display the monsters name, current and maximum HP, and armor class
    void describe() override;
};
#endif
