#include "Pet.h"                                                  // Pet care and lifespan
#include "Human.h"                                                // Human state
#include "Income.h"                                               // Happiness helper
#include "Credit.h"                                               // Verbose flag
#include "Economy.h"                                              // Inflation rate
#include "Random.h"                                               // Random helpers

#include <cstdio>                                                 // printf


namespace {

void pet_log(const Human& h, int year, int month, const std::string& msg) {
  if (!credit_is_verbose()) return;
  std::printf("[%04d-%02d] %-5s %s\n", year, month, h.name.c_str(), msg.c_str());
}

void pet_adopt(Human& h, Pet& p, int year, int month) {
  p.has_pet = true;
  p.is_dog = random_chance(0.5);
  p.age_months = 0;
  p.lifespan_months = p.is_dog ? DOG_LIFESPAN_MONTHS : CAT_LIFESPAN_MONTHS;
  p.monthly_cost = p.is_dog ? DOG_MONTHLY_COST : CAT_MONTHLY_COST;
  p.months_without_pet = 0;
  p.months_until_new_pet = 0;
  p.pets_total++;
  human_change_happiness(h, +15);
  pet_log(h, year, month, "в доме появился новый питомец: " + pet_kind_name(p));
}

} // namespace


void pet_init(Pet& p) {
  p = Pet{};
  p.has_pet = true;
  p.is_dog = false;
  p.age_months = 36;
  p.lifespan_months = CAT_LIFESPAN_MONTHS;
  p.monthly_cost = CAT_MONTHLY_COST;
  p.vet_yearly_cost = PET_VET_YEARLY;
  p.infl_year = INFL_PET_YEAR;
  p.pets_total = 1;
}

std::string pet_kind_name(const Pet& p) {
  return p.is_dog ? "Собака" : "Кот";
}

void pet_spend(Human& h, RUB amount) {
  if (amount <= 0) return;
  h.cash -= amount;
  h.total_expense += amount;
  h.pet.total_spent += amount;
}


// Without a pet: wait 2..5 months, then adopt a cat or a dog.
// With a pet: food, June vet checkup, rare illness, death at lifespan end.

void pet_monthly(Human& h, int year, int month) {
  Pet& p = h.pet;

  if (!p.has_pet) {
    p.months_without_pet++;
    if (p.months_until_new_pet == 0) {
      p.months_until_new_pet = random_range(NEW_PET_WAIT_MIN, NEW_PET_WAIT_MAX);
    }
    if (p.months_without_pet >= p.months_until_new_pet && !h.bankrupt) {
      pet_adopt(h, p, year, month);
    }
    return;
  }

  p.monthly_cost = money_inflate(p.monthly_cost, p.infl_year, 1);
  p.vet_yearly_cost = money_inflate(p.vet_yearly_cost, p.infl_year, 1);
  pet_spend(h, p.monthly_cost);
  p.age_months++;

  if (month == 6) {
    pet_spend(h, p.vet_yearly_cost);
    pet_log(h, year, month, "ветеринар (вакцинация " + pet_kind_name(p) + "): -" + money_format(p.vet_yearly_cost));
  }

  if (random_chance(PET_ILLNESS_CHANCE)) {
    const RUB bill = random_money(PET_VET_MIN, PET_VET_MAX);
    pet_spend(h, bill);
    human_change_happiness(h, -5);
    pet_log(h, year, month, "болезнь питомца, ветеринар: -" + money_format(bill) + " руб");
  }

  if (p.age_months >= p.lifespan_months) {
    p.has_pet = false;
    p.months_without_pet = 0;
    p.months_until_new_pet = 0;
    human_change_happiness(h, -30);
    pet_log(h, year, month, pet_kind_name(p) + " умер от старости (-30 счастья)");
  }
}

void pet_austerity(Pet& p) {
  if (p.monthly_cost > 1500) p.monthly_cost = 1500;
}

void pet_print(const Pet& p) {
  if (!p.has_pet) {
    std::printf("Питомец:                нет (всего было %d)\n", p.pets_total);
    return;
  }
  std::printf("Питомец:                %s, %d мес (всего питомцев: %d, трат всего %s руб)\n",
              pet_kind_name(p).c_str(),
              p.age_months,
              p.pets_total,
              money_format(p.total_spent).c_str());
}
