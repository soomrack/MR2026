#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>
#include <random>

using rub = long long; // храним в копейках, чтобы избежать погрешностей

std::vector<std::string> month_name = {
	"January", "February", "March", "April", "May", "June","July", "August", "September", "October", "November", "December"
};

double part_of_percent = 4;

struct sim_date {
	int year = 2026;
	int month = 1;
};

sim_date date;

std::string format_date() {
	std::string year_month = "[" + std::to_string(date.year) + ", " + month_name[date.month - 1] + "] ";
	return year_month;
}

std::random_device rd;
std::mt19937 gen(rd());

double random_range(double min, double max) {
	std::uniform_real_distribution<double> dist(min, max);
	return dist(gen);
}

rub calc_percent(rub amount, double percent) {
	return std::llround(amount * percent / 100.0);
}

bool check_chance(double chance) {
	if (random_range(0, 100) < chance) {
		return true;
	}
	else {
		return false;
	}
}

rub inflation(rub amount, double max_yearly_percent) {
	double monthly_percent = random_range(0.0, max_yearly_percent / 12.0);
	return std::llround(amount * (1.0 + monthly_percent / 100.0));
}

bool check_crisis() {
	part_of_percent = 4;
	if (check_chance(15) == true) {
		std::cout << format_date() << "A crisis year has begun!!!" << std::endl;
		part_of_percent += random_range(2, 4);
		return true;
	}
	else {
		part_of_percent = 4;
		return false;
	}
}

rub rubles_to_kopecks(rub rubles) {
	rub kopecks = rubles * 100;
	return kopecks;
}

rub price_of_own_flat = rubles_to_kopecks(5500000); // цена за 1-2 комнатную кв

std::string format_money(rub amount) {
	bool is_negative = false;
	if (amount < 0) {
		is_negative = true;
		amount = -amount;
	}
	rub rubles = amount / 100;
	rub kopecks = amount % 100;
	std::string rub_str = std::to_string(rubles);
	std::string grouped_rubles;
	int digits_added = 0;
	for (int i = static_cast<int>(rub_str.size()) - 1; i >= 0; --i) {
		if (digits_added > 0 && digits_added % 3 == 0) {
			grouped_rubles.push_back(' ');
		}
		grouped_rubles.push_back(rub_str[i]);
		digits_added++;
	}
	std::reverse(grouped_rubles.begin(), grouped_rubles.end());
	std::string kop_str = std::to_string(kopecks);
	if (kopecks < 10) {
		kop_str = "0" + kop_str;
	}
	std::string result;
	if (is_negative) {
		result += "-";
	}
	result += grouped_rubles + "." + kop_str + " RUB";

	return result;
}

struct job_data {
	std::string name = "";
	rub salary = rubles_to_kopecks(0);
	double salary_index = 1;
	double bonus_rate = 0;
	rub bonus = 0;
};

job_data create_manager() {
	job_data j;
	j.name = "Manager";
	j.salary = rubles_to_kopecks(55000);
	j.bonus_rate = 0.35;
	j.salary_index = random_range(1.05, 1.08);
	return j;
}

job_data create_reporter() {
	job_data j;
	j.name = "Reporter";
	j.salary = rubles_to_kopecks(85000);
	j.bonus_rate = 0.30;
	j.salary_index = random_range(1.05, 1.08);
	return j;
}

job_data create_tutor() {
	job_data j;
	j.name = "Tutor";
	j.salary = rubles_to_kopecks(25000);
	j.salary_index = random_range(1.04, 1.07);
	return j;
}

job_data create_freelancer() {
	job_data j;
	j.name = "Freelancer";
	j.salary = rubles_to_kopecks(40000);
	j.salary_index = random_range(1.02, 1.05);
	return j;
}

job_data create_none() {
	job_data j;
	j.name = "None";
	j.salary = rubles_to_kopecks(0);
	return j;
}

job_data manager = create_manager();
job_data reporter = create_reporter();
job_data tutor = create_tutor();
job_data freelancer = create_freelancer();
job_data none = create_none();

std::vector<std::string> pet_names = {
	"Galaxy Destroyer", "Man-Eater", "Anchovy", "Max Verstappen", "Crime Boss", "Marcy", "Lord of the Void", "Dark Prince", "Eminem", "Batman", 
	"Nuclear Reactor", "Thanos", "Gremlin", "Sardine", "Mayonnaise", "Ankle Biter", "Arthur", "Reaper", "Pickles", "Gleb", "Doom Slayer"
};

struct pet_data {
	bool is_alive = false;
	std::string name = "";
	rub costs = 0;
	int month_to_live = 0;
	double rate_of_diseases = 0;
	int months = 0;
};

pet_data create_pet() {
	pet_data p;
	p.costs = random_range(rubles_to_kopecks(3000), rubles_to_kopecks(8000));
	p.name = pet_names[std::lround(random_range(0, pet_names.size() - 1))];
	p.month_to_live = std::lround(random_range(5 * 12, 20 * 12));
	p.rate_of_diseases = random_range(5, 15) / 12;
	p.months = 0;
	return p;
}

struct costs_data {
	rub food = 0;// сумма за еду
	rub vegatebles = 0;
	rub meat = 0;
	rub sweets = 0;
	rub gazuava = 0;// на приколюхи
	rub utilities = 0;// сумма за ЖКХ + интернет
	rub jkh = 0;// ЖКХ
	rub internet = 0;
	rub medicine = 0;
	rub education = 0;
	rub sport = 0;
	rub yearly_taxes = 0;// НДФЛ, уплаченный за текущий год
	rub yearly_deductible_expenses = 0;// траты на медицину, спорт и учёбу за текущий год
	rub rent = 0;// аренда квартиры
	rub household_expenses = 0;// содержание дома в чистоте
	rub taxes = 0;
	rub total_taxes = 0;
	rub clothes = 0;
	rub unexpected_costs = 0;
	rub for_mortage = 0;
};

struct unexpected_costs {
	rub cost = 0;
	int points_of_happiness = 0;
	double chance_to_happen = 0;
	std::string name = "";
};

unexpected_costs create_broken_phone() {
	unexpected_costs u;
	u.cost = random_range(rubles_to_kopecks(5000), rubles_to_kopecks(15000));
	u.points_of_happiness = -25;
	u.chance_to_happen = random_range(0.5, 1.5);
	u.name = "Phone was broken";
	return u;
}

unexpected_costs create_broken_household_appliances() {// бытовая техника
	unexpected_costs u;
	u.cost = random_range(rubles_to_kopecks(10000), rubles_to_kopecks(35000));
	u.points_of_happiness = -40;
	u.chance_to_happen = random_range(0.5, 1.5);
	u.name = "Household appliances broke down";
	return u;
}

unexpected_costs create_friends_invited_to_event() {
	unexpected_costs u;
	u.cost = random_range(rubles_to_kopecks(5000), rubles_to_kopecks(20000));
	u.points_of_happiness = 35;
	u.chance_to_happen = random_range(2.0, 4.0);
	u.name = "Friends invited to event";
	return u;
}

void chance_of_unexpected_costs(unexpected_costs& u, double min, double max) {
	u.chance_to_happen = random_range(min, max);
}

unexpected_costs broken_phone = create_broken_phone();
unexpected_costs broken_household_appliances = create_broken_household_appliances();
unexpected_costs friends_invited_to_event = create_friends_invited_to_event();

void change_chance_of_unexpected_costs() {
	chance_of_unexpected_costs(broken_phone, 0.5, 1.5);
	chance_of_unexpected_costs(broken_household_appliances, 0.5, 1.5);
	chance_of_unexpected_costs(friends_invited_to_event, 2.0, 4.0);
}

struct disease {
	double chance_to_death = 0;
	double chance_to_heal = 0;
	rub costs_to_heal_per_month = 0;
	std::string name = "";
	int points_of_happiness = 0;
	double fall_sick = 0;
	bool is_sick = false;
};

disease create_caries() {
	disease d;
	d.fall_sick = 1.0;
	d.chance_to_death = 0;
	d.chance_to_heal = random_range(85, 95);
	d.costs_to_heal_per_month = random_range(rubles_to_kopecks(5000), rubles_to_kopecks(15000));
	d.points_of_happiness = -15;
	d.name = "Caries";
	return d;
}

disease create_cold() {
	disease d;
	d.fall_sick = 2.0;
	d.chance_to_death = 0;
	d.chance_to_heal = random_range(90, 98);
	d.costs_to_heal_per_month = random_range(rubles_to_kopecks(500), rubles_to_kopecks(2000));
	d.points_of_happiness = -5;
	d.name = "Cold";
	return d;
}

disease create_respiratory_tract_infection() {
	disease d;
	d.fall_sick = 1.0;
	d.chance_to_death = random_range(0.0, 0.5);
	d.chance_to_heal = random_range(75, 85);
	d.costs_to_heal_per_month = random_range(rubles_to_kopecks(3000), rubles_to_kopecks(8000));
	d.points_of_happiness = -15;
	d.name = "Respiratory tract infection";
	return d;
}

disease create_headache() {
	disease d;
	d.fall_sick = 1.5;
	d.chance_to_death = 0;
	d.chance_to_heal = random_range(90, 98);
	d.costs_to_heal_per_month = random_range(rubles_to_kopecks(300), rubles_to_kopecks(1500));
	d.points_of_happiness = -3;
	d.name = "Headache";
	return d;
}

disease create_stroke() {
	disease d;
	d.fall_sick = 0.2;
	d.chance_to_death = random_range(20, 35);
	d.chance_to_heal = random_range(70, 85);
	d.costs_to_heal_per_month = random_range(rubles_to_kopecks(15000), rubles_to_kopecks(35000));
	d.points_of_happiness = -50;
	d.name = "Stroke";
	return d;
}

void chances_of_diseases(disease& d, double fall_sick_min, double fall_sick_max, double death_min, double death_max, double heal_min, double heal_max) {
	d.fall_sick = random_range(fall_sick_min, fall_sick_max);
	d.chance_to_death = random_range(death_min, death_max);
	d.chance_to_heal = random_range(heal_min, heal_max);
}

disease caries = create_caries();
disease cold = create_cold();
disease respiratory_tract_infection = create_respiratory_tract_infection();
disease headache = create_headache();
disease stroke = create_stroke();

void change_chances_of_diseases() {
	chances_of_diseases(caries, 0.5, 1.5, 0, 0, 85, 95);
	chances_of_diseases(cold, 1.0, 3.0, 0, 0, 90, 98);
	chances_of_diseases(respiratory_tract_infection, 0.5, 1.5, 0.0, 0.5, 75, 85);
	chances_of_diseases(headache, 1.0, 2.0, 0, 0, 90, 98);
	chances_of_diseases(stroke, 0.1, 0.3, 20, 35, 70, 85);
}

struct sick {
	bool is_caries = false;
	bool is_cold = false;
	bool is_respiratory_tract_infection = false;
	bool is_headache = false;
	bool is_stroke = false;
};

struct person {
	std::string name;
	int age = 25;
	rub savings = 0;
	rub deposit = 0;
	costs_data costs;
	rub total_income = 0;
	rub total_costs = 0;
	rub min_savings = 0;
	int month_in_debt = 0;
	bool has_been_in_debt = false;
	job_data first_job;
	job_data second_job;
	rub sum_salary_per_year = 0;
	rub total_on_clothes = 0;
	int cnt_raises = 0;
	int cnt_decrease = 0;
	int chance_to_raise = 0;
	int chance_to_decrease = 0;
	rub refund = 0;
	bool is_alive = true;
	sick is_sick;
	int points_of_happiness = 0;
	int cnt_disease = 0;
	bool wants_mortage = false;
	rub safety_net = 0; //финансовая подушка безопасности
	rub mortgage = 0;
	bool has_own_flat = false;
	rub net_worth = 0;
	bool has_first_job = false;
	bool has_second_job = false;
	int cnt_of_losing_first_job = 0;
	int cnt_of_losing_second_job = 0;
	pet_data pet;
	rub total_on_pet = 0;
};

void process_unexpected_costs(person& p) {
	if (check_chance(broken_phone.chance_to_happen) == true) {
		p.costs.unexpected_costs += broken_phone.cost;
		p.points_of_happiness += broken_phone.points_of_happiness;
		std::cout << format_date() << p.name << "'s " << broken_phone.name << std::endl;
	}
	if (check_chance(friends_invited_to_event.chance_to_happen) == true) {
		p.costs.unexpected_costs += friends_invited_to_event.cost;
		p.points_of_happiness += friends_invited_to_event.points_of_happiness;
		std::cout << format_date() << p.name << "'s " << friends_invited_to_event.name << std::endl;
	}
	if (check_chance(broken_household_appliances.chance_to_happen) == true) {
		p.costs.unexpected_costs += broken_household_appliances.cost;
		p.points_of_happiness += broken_household_appliances.points_of_happiness;
		std::cout << format_date() << p.name << "'s " << broken_household_appliances.name << std::endl;
	}
}

bool is_sick(person& p, const disease& d) {
	if (check_chance(d.fall_sick) == true) {
		p.cnt_disease++;
		std::cout << format_date() << p.name << " fell ill with: " << d.name << std::endl;
		if (check_chance(d.chance_to_death) == true) {
			std::cout << format_date() << p.name << " passed away :(" << std::endl;
			p.is_alive = false;
		}
		else {
			p.points_of_happiness += d.points_of_happiness;
		}
		return true;
	}
	else {
		return false;
	}
}

void check_health(person& p) {
	if (p.is_alive == true) {
		if (p.is_sick.is_caries == false) {
			if (is_sick(p, caries) == true) {
				p.is_sick.is_caries = true;
			}
		}
		else if (check_chance(caries.chance_to_heal) == true) {
			p.is_sick.is_caries = false;
			std::cout << format_date() << p.name << " recovered from: " << caries.name << std::endl;
			p.points_of_happiness += 10;
		}
	}

	if (p.is_alive == true) {
		if (p.is_sick.is_respiratory_tract_infection == false) {
			if (is_sick(p, respiratory_tract_infection) == true) {
				p.is_sick.is_respiratory_tract_infection = true;
			}
		}
		else if (check_chance(respiratory_tract_infection.chance_to_heal) == true) {
			p.is_sick.is_respiratory_tract_infection = false;
			std::cout << format_date() << p.name << " recovered from: " << respiratory_tract_infection.name << std::endl;
			p.points_of_happiness += 10;
		}
	}

	if (p.is_alive == true) {
		if (p.is_sick.is_cold == false) {
			if (is_sick(p, cold) == true) {
				p.is_sick.is_cold = true;
			}
		}
		else if (check_chance(cold.chance_to_heal) == true) {
			p.is_sick.is_cold = false;
			std::cout << format_date() << p.name << " recovered from: " << cold.name << std::endl;
			p.points_of_happiness += 10;
		}
	}

	if (p.is_alive == true) {
		if (p.is_sick.is_headache == false) {
			if (is_sick(p, headache) == true) {
				p.is_sick.is_headache = true;
			}
		}
		else if (check_chance(headache.chance_to_heal) == true) {
			p.is_sick.is_headache = false;
			std::cout << format_date() << p.name << " recovered from: " << headache.name << std::endl;
			p.points_of_happiness += 10;
		}
	}

	if (p.is_alive == true) {
		if (p.is_sick.is_stroke == false) {
			if (is_sick(p, stroke) == true) {
				p.is_sick.is_stroke = true;
			}
		}
		else if (check_chance(stroke.chance_to_heal) == true) {
			p.is_sick.is_stroke = false;
			std::cout << format_date() << p.name << " recovered from: " << stroke.name << std::endl;
			p.points_of_happiness += 10;
		}
	}
}

void inflation_of_unexpected_cost(unexpected_costs& u, double min, double max) {
	u.cost = inflation(u.cost, part_of_percent + random_range(min, max));
}

void inflation_of_disease(disease& d, double min, double max) {
	d.costs_to_heal_per_month = inflation(d.costs_to_heal_per_month, part_of_percent + random_range(min, max));
}

void apply_global_inflation() {
	inflation_of_unexpected_cost(broken_phone, 1, 3);
	inflation_of_unexpected_cost(broken_household_appliances, 2, 5);
	inflation_of_unexpected_cost(friends_invited_to_event, 3, 6);
	inflation_of_disease(caries, 4, 6);
	inflation_of_disease(cold, 1, 4);
	inflation_of_disease(headache, 2, 3);
	inflation_of_disease(respiratory_tract_infection, 3, 7);
	inflation_of_disease(stroke, 2, 6);
	price_of_own_flat = inflation(price_of_own_flat, part_of_percent + random_range(5, 9));
}

void apply_monthly_inflation(person& p) {
	p.costs.vegatebles = inflation(p.costs.vegatebles, part_of_percent + random_range(1, 3));
	p.costs.meat = inflation(p.costs.meat, part_of_percent + random_range(2, 6));
	p.costs.sweets = inflation(p.costs.sweets, part_of_percent + random_range(3, 8));
	p.costs.gazuava = inflation(p.costs.gazuava, part_of_percent + random_range(1, 2));
	p.costs.rent = inflation(p.costs.rent, part_of_percent + random_range(4, 8));
	p.costs.medicine = inflation(p.costs.medicine, part_of_percent + random_range(2, 7));
	p.costs.household_expenses = inflation(p.costs.household_expenses, part_of_percent + random_range(1, 4));
	p.costs.sport = inflation(p.costs.sport, part_of_percent + random_range(1, 4));
	p.costs.education = inflation(p.costs.education, part_of_percent + random_range(1, 5));
	p.costs.internet = inflation(p.costs.internet, part_of_percent + random_range(1, 2));
	p.costs.clothes = inflation(p.costs.clothes, part_of_percent + random_range(1, 6));
	p.pet.costs = inflation(p.pet.costs, part_of_percent + random_range(3, 6));
}

void process_food_expenses(person& p) {
	p.costs.food = p.costs.gazuava + p.costs.meat + p.costs.vegatebles + p.costs.sweets;
	if (date.month == 12) {
		p.costs.food += calc_percent(p.costs.food, random_range(15, 20));
	}
}

void process_utilities_expenses(person& p) {
	p.costs.utilities = p.costs.jkh + p.costs.internet;
	if ((date.month >= 1 && date.month <= 4) || (date.month >= 10 && date.month <= 12)) {
		rub old_jkh = p.costs.jkh;
		p.costs.jkh += calc_percent(old_jkh, random_range(10, 15));
		p.costs.utilities = p.costs.jkh + p.costs.internet;
		p.costs.jkh = old_jkh;
	}
}

void apply_yearly_inflation(person& p) {
	if (date.month == 7) {
		p.costs.jkh = inflation(p.costs.jkh, (part_of_percent + 6) * 12);
	}
}

void add_income(person& p, rub amount) {
	if (amount <= 0) return;
	p.savings += amount;
	p.total_income += amount;
}

void pay_costs(person& p, rub amount) {
	if (amount <= 0) return;
	p.savings -= amount;
	p.total_costs += amount;
}

void process_mortage(person& p) {
	if (p.is_alive == false) {
		return;
	}
	const double yearly_rate = 12.5;
	const double monthly_rate_percent = yearly_rate / 12.0; // ~1.04% в месяц
	if (p.has_own_flat == false) {
		rub initial_payment = calc_percent(price_of_own_flat, 20);
		if (p.deposit >= initial_payment) {
			p.has_own_flat = true;
			p.points_of_happiness += 80;
			std::cout << format_date() << p.name << " bought a flat for " << format_money(price_of_own_flat) << "!!!" << std::endl;
			p.deposit -= initial_payment;
			p.total_costs += initial_payment;
			p.mortgage = price_of_own_flat - initial_payment;
			p.costs.rent = 0;
			double r = monthly_rate_percent / 100.0;
			int months = 15 * 12;
			double factor = std::pow(1.0 + r, months);
			p.costs.for_mortage = std::llround(p.mortgage * r * factor / (factor - 1.0));
		}
	}
	else if (p.mortgage > 0) {
		rub percent = calc_percent(p.mortgage, monthly_rate_percent);
		rub payment = std::min(p.costs.for_mortage, p.mortgage + percent);
		pay_costs(p, payment);
		p.mortgage = p.mortgage + percent - payment;
		if (p.mortgage <= 0) {
			p.mortgage = 0;
			p.costs.for_mortage = 0;
			std::cout << format_date() << p.name << " paid off the mortgage!!!" << std::endl;
			p.points_of_happiness += 100;
		}
	}
}

void apply_monthly_costs(person& p) {
	if (date.month % 3 == 0) {
		pay_costs(p, p.costs.clothes);
		p.total_on_clothes += p.costs.clothes;
	}
	process_utilities_expenses(p);
	process_food_expenses(p);
	pay_costs(p, p.costs.food);
	pay_costs(p, p.costs.household_expenses);
	pay_costs(p, p.costs.rent);
	pay_costs(p, p.costs.utilities);
	pay_costs(p, p.costs.taxes);
	pay_costs(p, p.costs.medicine);
	pay_costs(p, p.costs.sport);
	pay_costs(p, p.costs.education);
	rub treatment_costs = 0;
	if (p.is_sick.is_caries) {
		treatment_costs += caries.costs_to_heal_per_month;
	}
	if (p.is_sick.is_cold) {
		treatment_costs += cold.costs_to_heal_per_month;
	}
	if (p.is_sick.is_headache) {
		treatment_costs += headache.costs_to_heal_per_month;
	}
	if (p.is_sick.is_respiratory_tract_infection) {
		treatment_costs += respiratory_tract_infection.costs_to_heal_per_month;
	}
	if (p.is_sick.is_stroke) {
		treatment_costs += stroke.costs_to_heal_per_month;
	}
	pay_costs(p, treatment_costs);
	p.costs.yearly_deductible_expenses += p.costs.medicine + p.costs.sport + p.costs.education + treatment_costs;
	pay_costs(p, p.costs.unexpected_costs);
}

void update_person_age(person& p) {
	p.age++;
}

void next_month() {
	date.month++;
	if (date.month > 12) {
		date.month = 1;
		date.year++;
	}
}

void calculate_progressive_ndfl(person& p) {
	p.sum_salary_per_year += p.first_job.salary + p.first_job.bonus + p.second_job.salary;
	if (p.sum_salary_per_year <= rubles_to_kopecks(2400000)) {
		p.costs.taxes = (p.first_job.salary + p.first_job.bonus + p.second_job.salary) * 13 / 100;
		p.costs.total_taxes += p.costs.taxes;
	}
	else if (p.sum_salary_per_year <= rubles_to_kopecks(5000000)) {
		p.costs.taxes = (p.first_job.salary + p.first_job.bonus + p.second_job.salary) * 15 / 100;
		p.costs.total_taxes += p.costs.taxes;
	}
	else if (p.sum_salary_per_year <= rubles_to_kopecks(20000000)) {
		p.costs.taxes = (p.first_job.salary + p.first_job.bonus + p.second_job.salary) * 18 / 100;
		p.costs.total_taxes += p.costs.taxes;
	}
	else if (p.sum_salary_per_year <= rubles_to_kopecks(50000000)) {
		p.costs.taxes = (p.first_job.salary + p.first_job.bonus + p.second_job.salary) * 20 / 100;
		p.costs.total_taxes += p.costs.taxes;
	}
	else if (p.sum_salary_per_year > rubles_to_kopecks(50000000)) {
		p.costs.taxes = (p.first_job.salary + p.first_job.bonus + p.second_job.salary) * 22 / 100;
		p.costs.total_taxes += p.costs.taxes;
	}
	p.costs.yearly_taxes += p.costs.taxes;
}

rub process_tax_refund(person& p) {
	rub deductible_base = p.costs.yearly_deductible_expenses;
	rub max_base = rubles_to_kopecks(150000);
	if (deductible_base > max_base) {
		deductible_base = max_base;
	}
	p.refund = calc_percent(deductible_base, 13.0);
	if (p.refund > p.costs.yearly_taxes) {
		p.refund = p.costs.yearly_taxes;
	}
	p.costs.yearly_deductible_expenses = 0;
	p.costs.yearly_taxes = 0;
	return p.refund;
}

void index_salary(job_data& job) {
	if (date.month == 12) {
		job.salary = std::llround(job.salary * job.salary_index);
	}
}

void process_career_changes(person& p, int raise, int decrease) {
	if (p.has_first_job)
	{
		if (date.month == 7) {
			if (check_chance(raise)) {
				p.first_job.salary += std::llround(p.first_job.salary * random_range(7, 13) / 100.0);
				p.cnt_raises++;
				std::cout << format_date() << p.name << " got promoted!\n";
				p.points_of_happiness += 20;
			}
			else if (check_chance(decrease)) {
				p.first_job.salary -= std::llround(p.first_job.salary * random_range(6, 10) / 100.0);
				p.cnt_decrease++;
				std::cout << format_date() << p.name << " got demoted :(\n";
				p.points_of_happiness -= 25;
			}
		}
	}
}

void try_adopt_pet(person& p) {
	if (p.pet.is_alive == false && check_chance(random_range(30.0/12.0, 50.0 /12.0))) {
		p.pet = create_pet();
		p.pet.is_alive = true;
		rub costs = std::lround(random_range(rubles_to_kopecks(8000), rubles_to_kopecks(20000)));
		p.total_on_pet += costs;
		pay_costs(p, costs);
		p.points_of_happiness += std::lround(random_range(35, 60));
		std::cout << format_date() << p.name << " has new pet. Its name is " << p.pet.name << std::endl;
	}
}

void process_pet_expenses(person& p) {
	if (p.pet.is_alive) {
		pay_costs(p, p.pet.costs);
		p.total_on_pet += p.pet.costs;
		p.points_of_happiness += std::lround(random_range(2, 4));
		if (check_chance(p.pet.rate_of_diseases * p.pet.months / 12)) {
			pay_costs(p, p.pet.costs + calc_percent(p.pet.costs, 30));
			p.total_on_pet += p.pet.costs + calc_percent(p.pet.costs, 30);
		}
	}
}

void update_pet_age(person& p) {
	if (p.pet.is_alive) {
		p.pet.months++;
		if (p.pet.month_to_live == p.pet.months) {
			p.pet.is_alive = false;
			p.pet.costs = 0;
			p.points_of_happiness += std::lround(random_range(-80, -50));
			std::cout << format_date() << p.name << "'s pet " << p.pet.name << " is dead. RIP" << std::endl;
		}
	}
}

void persons_pet(person& p) {
	try_adopt_pet(p);
	process_pet_expenses(p);
	update_pet_age(p);
}

person create_vera() {
	person p;
	p.name = "Vera";
	p.age = 22;
	p.has_first_job = true;
	p.first_job = manager;
	p.has_second_job = true;
	p.second_job = tutor;
	p.savings = rubles_to_kopecks(30000);
	p.min_savings = p.savings;
	p.costs.meat = rubles_to_kopecks(6000);
	p.costs.vegatebles = rubles_to_kopecks(4000);
	p.costs.sweets = rubles_to_kopecks(3000);
	p.costs.gazuava = rubles_to_kopecks(3000);
	p.costs.household_expenses = rubles_to_kopecks(3500);
	p.costs.jkh = rubles_to_kopecks(3000);
	p.costs.internet = rubles_to_kopecks(1000);
	p.costs.rent = rubles_to_kopecks(25000);
	p.chance_to_raise = 15;
	p.chance_to_decrease = 8;
	p.costs.education = rubles_to_kopecks(3000);
	p.costs.medicine = rubles_to_kopecks(2000);
	p.costs.sport = rubles_to_kopecks(3000);
	p.costs.clothes = rubles_to_kopecks(10000);
	p.wants_mortage = true;
	return p;
}

person create_anton() {
	person p;
	p.name = "Anton";
	p.age = 26;
	p.has_first_job = true;
	p.first_job = reporter;
	p.has_second_job = false;
	p.second_job = none;
	p.savings = rubles_to_kopecks(80000);
	p.min_savings = p.savings;
	p.costs.meat = rubles_to_kopecks(8000);
	p.costs.vegatebles = rubles_to_kopecks(6000);
	p.costs.sweets = rubles_to_kopecks(2000);
	p.costs.gazuava = rubles_to_kopecks(4000);
	p.costs.household_expenses = rubles_to_kopecks(4000);
	p.costs.jkh = rubles_to_kopecks(3200);
	p.costs.internet = rubles_to_kopecks(1500);
	p.costs.rent = rubles_to_kopecks(30000);
	p.chance_to_raise = 15;
	p.chance_to_decrease = 7;
	p.costs.education = rubles_to_kopecks(0);
	p.costs.medicine = rubles_to_kopecks(2000);
	p.costs.sport = rubles_to_kopecks(4000);
	p.costs.clothes = rubles_to_kopecks(12000);
	p.wants_mortage = false;
	return p;
}

void update_debt_status(person& p) {
	if (p.savings < 0) {
		pay_costs(p, calc_percent(-p.savings, 20.0/ 12.0));
		p.month_in_debt++;
		p.points_of_happiness -= 15;
		p.has_been_in_debt = true;
	}
	if (p.min_savings > p.savings) {
		p.min_savings = p.savings;
	}
}

void process_deposit(person& p) {
	if (p.savings > p.safety_net) {
		p.deposit += p.savings - p.safety_net;
		p.savings -= p.savings - p.safety_net;
	}
	else if (p.savings < p.safety_net && p.deposit > 0) {
		rub need = p.safety_net - p.savings;
		rub withdraw = std::min(need, p.deposit);
		p.deposit -= withdraw;
		p.savings += withdraw;
	}
	if (p.deposit > 0) {
		double yearly_rate = random_range(part_of_percent + 4.0, part_of_percent + 8.0);
		rub percent = calc_percent(p.deposit, yearly_rate / 12.0);
		p.deposit += percent;
		p.total_income += percent;
	}
}

rub calc_net_worth(const person& p) {
	rub flat_value = 0;
	if (p.has_own_flat) {
		flat_value = price_of_own_flat;
	}
	else {
		flat_value = 0;
	}
	return p.savings + p.deposit + flat_value - p.mortgage;
}

void process_job_events(person& p) {
	if (!p.has_second_job) {
		if (check_chance(20.0)) { //шанс найти, если нет подработки
			p.has_second_job = true;
			if (p.name == "Vera") {
				p.second_job = tutor;
				std::cout << format_date() << p.name << " found second job: Tutor" << std::endl;
				p.points_of_happiness += 30;
			}
			else {
				p.second_job = freelancer;
				std::cout << format_date() << p.name << " found second job: Freelancer" << std::endl;
				p.points_of_happiness += 30;
			}
		}
	}
	else if (check_chance(10.0 / 12.0)) { //шанс потерять, если подработка есть
		p.cnt_of_losing_second_job++;
		p.has_second_job = false;
		p.points_of_happiness -= 20;
		p.second_job = none;
		std::cout << format_date() << p.name << " lost second job :(" << std::endl;
	}

	if (!p.has_first_job) {
		if (check_chance(40.0)) { //шанс найти, если нет основной работы
			p.has_first_job = true;
			if (p.name == "Vera") {
				p.first_job = manager;
				std::cout << format_date() << p.name << " found first job: Manager" << std::endl;
				p.points_of_happiness += 50;
			}
			else {
				p.first_job = reporter;
				std::cout << format_date() << p.name << " found first job: Reporter" << std::endl;
				p.points_of_happiness += 50;
			}
		}
	}
	else if (check_chance(8.0 / 12.0)) { //шанс потерять, если основная работа есть
		p.cnt_of_losing_first_job++;
		p.has_first_job = false;
		p.points_of_happiness -= 40;
		p.first_job = none;
		std::cout << format_date() << p.name << " lost first job :(" << std::endl;
	}
}

void simulate_month(person& p) {
	p.safety_net = 0;
	change_chances_of_diseases();
	change_chance_of_unexpected_costs();
	check_health(p);
	if (p.is_alive == true) {
		process_unexpected_costs(p);
		process_career_changes(p, p.chance_to_raise, p.chance_to_decrease);
		rub monthly_income = p.first_job.salary + p.second_job.salary;
		if (date.month == 12) {
			p.first_job.bonus = std::llround(p.first_job.salary * p.first_job.bonus_rate);
			monthly_income += p.first_job.bonus;
		}
		else {
			p.first_job.bonus = 0;
		}
		add_income(p, monthly_income);
		calculate_progressive_ndfl(p);
		apply_monthly_costs(p);
		persons_pet(p);
		if (date.month == 12) {
			update_person_age(p);
			p.sum_salary_per_year = 0;
			add_income(p, process_tax_refund(p));
			p.refund = 0;
		}
		apply_monthly_inflation(p);
		apply_yearly_inflation(p);
		if (p.wants_mortage) {
			process_mortage(p);
		}
		p.safety_net = (p.costs.food + p.costs.rent + p.costs.utilities + p.costs.household_expenses + p.costs.for_mortage) * 5;
		process_deposit(p);
		update_debt_status(p);
		index_salary(p.first_job);
		index_salary(p.second_job);
		p.points_of_happiness += 2;
		p.costs.unexpected_costs = 0;
		process_job_events(p);
	}
}

void print_yearly_checkpoint(const person& p) {
	std::cout << format_date() << p.name << " (age " << p.age << ") | Balance: " << format_money(p.savings) << "; Deposit: " << format_money(p.deposit) << std::endl;
	std::cout << p.name << "'s first job: " << p.first_job.name << ", second job: " << p.second_job.name << std::endl;
}

void print_final_report(person& p) {
	p.net_worth = calc_net_worth(p);
	std::cout << "=== Final Report: " << p.name << " ===" << std::endl;
	if (p.is_alive == true) {
		std::cout << "Status: Alive" << std::endl;
	}
	else {
		std::cout << "Status: Deceased" << std::endl;
	}
	std::cout << "Age: " << p.age << std::endl;
	std::cout << "Current balance: " << format_money(p.savings) << std::endl;
	std::cout << "Money on deposit: " << format_money(p.deposit) << std::endl;
	std::cout << "Mortgage: " << format_money(p.mortgage) << std::endl;
	std::cout << "Net Worth: " << format_money(p.net_worth) << std::endl;
	if (p.has_own_flat) {
		std::cout << "Own flat value: " << format_money(price_of_own_flat) << std::endl;
	}
	else {
		std::cout << "Own flat value: None" << std::endl;
	}
	std::cout << "Total income: " << format_money(p.total_income) << std::endl;
	std::cout << "Total expenses: " << format_money(p.total_costs) << std::endl;
	std::cout << "Spent on clothes: " << format_money(p.total_on_clothes) << std::endl;
	std::cout << "Spent on pets: " << format_money(p.total_on_pet) << std::endl;
	std::cout << "Happiness points: " << p.points_of_happiness << std::endl;
	std::cout << "Promotions: " << p.cnt_raises << std::endl;
	std::cout << "Demotions: " << p.cnt_decrease << std::endl;
	std::cout << "Illnesses: " << p.cnt_disease << std::endl;
	std::cout << "Total taxes paid: " << format_money(p.costs.total_taxes) << std::endl;
	std::cout << "Minimum balance: " << format_money(p.min_savings) << std::endl;
	std::cout << "Months in debt: " << p.month_in_debt << std::endl;
	std::cout << "Times of losing first job: " << p.cnt_of_losing_first_job << std::endl;
	std::cout << "Times of losing second job: " << p.cnt_of_losing_second_job << std::endl << std::endl;
}

void compare_money(const person& p1, const person& p2, rub p1x, rub p2y, std::string str) {
	if (p1x == p2y) {
		std::cout << str << ": tie" << std::endl;
	}
	if (p1x > p2y) {
		if (p2y <= 0) {
			std::cout << str << ": " << p1.name << ", higher by " << format_money(p1x - p2y) << std::endl;
		}
		else {
			long long diff_percent = std::llround(static_cast<double>(p1x - p2y) / p2y * 100);
			if (diff_percent < 0) {
				diff_percent *= -1;
			}
			std::cout << str << ": " << p1.name << ", higher by " << format_money(p1x - p2y) << " (" << diff_percent << "%)" << std::endl;
		}
	}
	if (p1x < p2y) {
		if (p1x <= 0) {
			std::cout << str << ": " << p2.name << ", higher by " << format_money(p2y - p1x) << std::endl;
		}
		else {
			long long diff_percent = std::llround(static_cast<double>(p2y - p1x) / p1x * 100);
			if (diff_percent < 0) {
				diff_percent *= -1;
			}
			std::cout << str << ": " << p2.name << ", higher by " << format_money(p2y - p1x) << " (" << diff_percent << "%)" << std::endl;
		}
	}
}

void compare(const person& p1, const person& p2, rub p1x, rub p2y, std::string str) {
	if (p1x == p2y) {
		std::cout << str << ": tie" << std::endl;
	}
	if (p1x > p2y) {
		if (p2y <= 0) {
			std::cout << str << ": " << p1.name << ", higher by " << (p1x - p2y) << std::endl;
		}
		else {
			long long diff_percent = std::llround(static_cast<double>(p1x - p2y) / p2y * 100);
			if (diff_percent < 0) {
				diff_percent *= -1;
			}
			std::cout << str << ": " << p1.name << ", higher by " << (p1x - p2y) << " (" << diff_percent << "%)" << std::endl;
		}
	}
	if (p1x < p2y) {
		if (p1x <= 0) {
			std::cout << str << ": " << p2.name << ", higher by " << (p2y - p1x) << std::endl;
		}
		else {
			long long diff_percent = std::llround(static_cast<double>(p2y - p1x) / p1x * 100);
			if (diff_percent < 0) {
				diff_percent *= -1;
			}
			std::cout << str << ": " << p2.name << ", higher by " << (p2y - p1x) << " (" << diff_percent << "%)" << std::endl;
		}
	}
}

void print_comparison_summary(person& p1, person& p2) {
	p1.net_worth = calc_net_worth(p1);
	p2.net_worth = calc_net_worth(p2);
	std::cout << "=== MODEL COMPARISON ===" << std::endl;
	compare_money(p1, p2, p1.savings, p2.savings, "CARD");
	compare_money(p1, p2, p1.deposit, p2.deposit, "TOP SAVER");
	compare_money(p1, p2, p1.mortgage, p2.mortgage, "REMAINING MORTGAGE");
	compare_money(p1, p2, p1.net_worth, p2.net_worth, "TOP NET WORTH");
	compare_money(p1, p2, p1.total_income, p2.total_income, "TOP EARNER");
	compare_money(p1, p2, p1.total_costs, p2.total_costs, "BIGGEST SPENDER");
	compare_money(p1, p2, p1.total_on_clothes, p2.total_on_clothes, "FASHIONISTA");
	compare_money(p1, p2, p1.total_on_pet, p2.total_on_pet, "PET'S OWNER");
	compare(p1, p2, p1.points_of_happiness, p2.points_of_happiness, "HAPPIEST");
	compare(p1, p2, p1.cnt_raises, p2.cnt_raises, "CAREER CLIMBER");
	compare(p1, p2, p1.cnt_decrease, p2.cnt_decrease, "MOST DEMOTIONS");
	compare(p1, p2, p1.cnt_disease, p2.cnt_disease, "MOST ILLNESSES");
	compare_money(p1, p2, p1.costs.total_taxes, p2.costs.total_taxes, "TOP TAXPAYER");
	compare_money(p1, p2, p1.min_savings, p2.min_savings, "SAFETY NET");
	compare(p1, p2, p1.month_in_debt, p2.month_in_debt, "MOST MONTHS IN DEBT");
}

int main()
{
	person vera = create_vera();
	person anton = create_anton();

	int total_months = 25 * 12;
	for (int step = 0; step < total_months; step++) {
		if (date.month == 1) {
			check_crisis();
		}
		simulate_month(vera);
		simulate_month(anton);
		apply_global_inflation();

		if (date.month == 12) {
			index_salary(manager);
			index_salary(reporter);
			index_salary(tutor);
			index_salary(freelancer);
			print_yearly_checkpoint(vera);
			print_yearly_checkpoint(anton);
			std::cout << std::endl;
		}
		next_month();
	}
	print_final_report(vera);
	std::cout << "\n";
	print_final_report(anton);
	print_comparison_summary(vera, anton);
	return 0;
}