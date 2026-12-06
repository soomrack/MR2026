#pragma once

using HP = double;
using RUB = unsigned long long int;

struct Pet {
    HP health;
    RUB cost;
    RUB cost_monthly_maintenance;
    bool active;
};

extern Pet agama;
void peter_agama();