#ifndef ROSTER_H
#define ROSTER_H

#include "combatant.h"

void sort_by_initiative(Combatant* roster[], int count);

int find_by_name(Combatant* roster[], int count, const std::string& name);

void print_roster(Combatant* roster[], int count);

void run_round(Combatant* roster[], int count);

bool combat_over(Combatant* roster[], int count);

#endif
