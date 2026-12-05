#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>
#include <random>
#include <iomanip>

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

int log_mode = 2;

const std::string RESET = "\033[0m";
const std::string BOLD = "\033[1m";
const std::string RED = "\033[31m";
const std::string GREEN = "\033[32m";
const std::string YELLOW = "\033[33m";
const std::string CYAN = "\033[36m";
const std::string MAGENTA = "\033[35m";
const std::string GRAY = "\033[90m";

std::string get_tag_color(const std::string& tag) {
	if (tag == "[LIFE]" || tag == "[CRISIS]") {
		return RED;
	}
	else if (tag == "[HOME]" || tag == "[CAR]") {
		return GREEN;
	}
	else if (tag == "[JOB]") {
		return CYAN;
	}
	else if (tag == "[PET]") {
		return MAGENTA;
	}
	else if (tag == "[MED]" || tag == "[VET]" || tag == "[EVENT]") {
		return YELLOW;
	}
	return RESET;
}

void choose_log_mod() {
	int prom_log_mode;
	std::cout << "Choose log mod:" << std::endl;
	std::cout << "1 - Summary table only" << std::endl;
	std::cout << "2 - Key milestones + table" << std::endl;
	std::cout << "3 - Full chronicle + table" << std::endl;
	std::cin >> prom_log_mode;
	if (prom_log_mode == 1) {
		log_mode = 1;
	}
	else if (prom_log_mode == 3) {
		log_mode = 3;
	}
	else {
		log_mode = 2;
	}
	std::cout << "\033[2J\033[H";
}

void log_event(int min_level, const std::string& tag, const std::string& text) {
	if (log_mode >= min_level) {
		std::string short_month_name = "[" + month_name[date.month - 1].substr(0, 3) + "] ";
		std::string long_tag = tag;
		std::string critical_situation = "";
		if (get_tag_color(tag) == RED) {
			critical_situation = get_tag_color(tag);
		}
		std::cout << GRAY << short_month_name << RESET << std::left << get_tag_color(tag) << std::setw(9) << long_tag << RESET << critical_situation << text << RESET << std::endl;
		std::cout << std::endl;
	}
}

void print_year_header() {
	if (log_mode >= 2) {
		if (date.month == 1) {
			std::cout << BOLD << CYAN << "====================== " << date.year << " ======================" << RESET << std::endl;
			std::cout << std::endl;
		}
	}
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
	if (date.month != 1) {
		return false;
	}
	part_of_percent = 4;
	if (check_chance(15) == true) {
		log_event(2, "[CRISIS]", "A crisis year has begun!!!");
		part_of_percent += random_range(2, 4);
		return true;
	}
	return false;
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

struct car_data {
	rub monthly_cost = 0;
	std::string name = "";
	rub cost = rubles_to_kopecks(0);
	int month_old = 0;
	rub calendar_costs = 0;
};

car_data create_no_car() {
	car_data c;
	c.name = "";
	c.monthly_cost = rubles_to_kopecks(0);
	c.cost = rubles_to_kopecks(0);
	c.calendar_costs = rubles_to_kopecks(0);
	return c;
}

car_data create_hatchback() {
	car_data c;
	c.name = "Hatchback";
	c.monthly_cost = rubles_to_kopecks(10000);
	c.cost = rubles_to_kopecks(1500000);
	c.calendar_costs = rubles_to_kopecks(15000);
	return c;
}

car_data create_crossover() {
	car_data c;
	c.name = "Crossover";
	c.monthly_cost = rubles_to_kopecks(13000);
	c.cost = rubles_to_kopecks(2200000);
	c.calendar_costs = rubles_to_kopecks(20000);
	return c;
}

car_data create_coupe() {
	car_data c;
	c.name = "Coupe";
	c.monthly_cost = rubles_to_kopecks(16000);
	c.cost = rubles_to_kopecks(2800000);
	c.calendar_costs = rubles_to_kopecks(25000);
	return c;
}

car_data create_sedan() {
	car_data c;
	c.name = "Sedan";
	c.monthly_cost = rubles_to_kopecks(12000);
	c.cost = rubles_to_kopecks(1900000);
	c.calendar_costs = rubles_to_kopecks(18000);
	return c;
}

car_data no_car = create_no_car();
car_data hatchback = create_hatchback();
car_data crossover = create_crossover();
car_data coupe = create_coupe();
car_data sedan = create_sedan();

struct car_event_data {
	std::string name = "";
	double chance_to_happen = 0;
	double chance_to_dead = 0;
	int lose_points_of_happiness = 0;
	rub cost_of_event = 0;
};

car_event_data create_accident() {
	car_event_data ce;
	ce.name = "Accident";
	ce.chance_to_happen = 0.08;
	ce.chance_to_dead = 3.0;
	ce.lose_points_of_happiness = -35;
	ce.cost_of_event = rubles_to_kopecks(120000);
	return ce;
}

car_event_data create_punctured_tire() {
	car_event_data ce;
	ce.name = "Punctured tire";
	ce.chance_to_happen = 1.0;
	ce.chance_to_dead = 0;
	ce.lose_points_of_happiness = -5;
	ce.cost_of_event = rubles_to_kopecks(5000);
	return ce;
}

car_event_data create_breaking() {
	car_event_data ce;
	ce.name = "Breaking";
	ce.chance_to_happen = 0.8;
	ce.chance_to_dead = 0;
	ce.lose_points_of_happiness = -12;
	ce.cost_of_event = rubles_to_kopecks(25000);
	return ce;
}

car_event_data breaking = create_breaking();
car_event_data punctured_tire = create_punctured_tire();
car_event_data accident = create_accident();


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
	j.salary = rubles_to_kopecks(65000);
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
	j.salary = rubles_to_kopecks(20000);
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

rub base_transport_cost = rubles_to_kopecks(3500);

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
	rub transport = base_transport_cost;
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
	std::string status = "Alive";
	rub own_flat_value = 0;
	car_data car;
	int wants_to_buy_car = 0;
	rub total_on_car = 0;
};

void process_unexpected_costs(person& p) {
	if (check_chance(broken_phone.chance_to_happen) == true) {
		p.costs.unexpected_costs += broken_phone.cost;
		p.points_of_happiness += broken_phone.points_of_happiness;
		std::string text1 = p.name + "'s " + broken_phone.name;
		log_event(3, "[EVENT]", text1);
	}
	if (check_chance(friends_invited_to_event.chance_to_happen) == true) {
		p.costs.unexpected_costs += friends_invited_to_event.cost;
		p.points_of_happiness += friends_invited_to_event.points_of_happiness;
		std::string text1 = p.name + "'s " + friends_invited_to_event.name;
		log_event(3, "[EVENT]", text1);
	}
	if (check_chance(broken_household_appliances.chance_to_happen) == true) {
		p.costs.unexpected_costs += broken_household_appliances.cost;
		p.points_of_happiness += broken_household_appliances.points_of_happiness;
		std::string text1 = p.name + "'s " + broken_household_appliances.name;
		log_event(3, "[EVENT]", text1);
	}
}

bool is_sick(person& p, const disease& d) {
	if (check_chance(d.fall_sick) == true) {
		p.cnt_disease++;
		std::string text1 = p.name + " fell ill with: " + d.name;
		log_event(3, "[MED]", text1);
		if (check_chance(d.chance_to_death) == true) {
			std::string text2 = p.name + " passed away :(";
			log_event(2, "[LIFE]", text2);
			p.is_alive = false;
			p.status = "Dead";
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
			std::string text1 = p.name + " recovered from: " + caries.name;
			log_event(3, "[MED]", text1);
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
			std::string text1 = p.name + " recovered from: " + respiratory_tract_infection.name;
			log_event(3, "[MED]", text1);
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
			std::string text1 = p.name + " recovered from: " + cold.name;
			log_event(3, "[MED]", text1);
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
			std::string text1 = p.name + " recovered from: " + headache.name;
			log_event(3, "[MED]", text1);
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
			std::string text1 = p.name + " recovered from: " + stroke.name;
			log_event(3, "[MED]", text1);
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
	base_transport_cost = inflation(base_transport_cost, part_of_percent + random_range(1, 5));
	hatchback.cost = inflation(hatchback.cost, part_of_percent + random_range(1, 4));
	crossover.cost = inflation(crossover.cost, part_of_percent + random_range(1, 3));
	sedan.cost = inflation(sedan.cost, part_of_percent + random_range(1, 5));
	coupe.cost = inflation(coupe.cost, part_of_percent + random_range(1, 2));
	hatchback.monthly_cost = inflation(hatchback.monthly_cost, part_of_percent + random_range(1, 4));
	crossover.monthly_cost = inflation(crossover.monthly_cost, part_of_percent + random_range(1, 3));
	sedan.monthly_cost = inflation(sedan.monthly_cost, part_of_percent + random_range(1, 5));
	coupe.monthly_cost = inflation(coupe.monthly_cost, part_of_percent + random_range(1, 2));
	hatchback.calendar_costs = inflation(hatchback.calendar_costs, part_of_percent + random_range(1, 4));
	crossover.calendar_costs = inflation(crossover.calendar_costs, part_of_percent + random_range(1, 3));
	sedan.calendar_costs = inflation(sedan.calendar_costs, part_of_percent + random_range(1, 5));
	coupe.calendar_costs = inflation(coupe.calendar_costs, part_of_percent + random_range(1, 2));
	inflation_of_disease(caries, 4, 6);
	inflation_of_disease(cold, 1, 4);
	inflation_of_disease(headache, 2, 3);
	inflation_of_disease(respiratory_tract_infection, 3, 7);
	inflation_of_disease(stroke, 2, 6);
	price_of_own_flat = inflation(price_of_own_flat, part_of_percent + random_range(10, 14));
	breaking.cost_of_event = inflation(breaking.cost_of_event, part_of_percent + random_range(1, 3));
	punctured_tire.cost_of_event = inflation(punctured_tire.cost_of_event, part_of_percent + random_range(1, 5));
	accident.cost_of_event = inflation(accident.cost_of_event, part_of_percent + random_range(1, 3));
}

void apply_monthly_inflation(person& p) {
	p.costs.vegatebles = inflation(p.costs.vegatebles, part_of_percent + random_range(1, 3));
	p.costs.meat = inflation(p.costs.meat, part_of_percent + random_range(2, 6));
	p.costs.sweets = inflation(p.costs.sweets, part_of_percent + random_range(3, 8));
	p.costs.gazuava = inflation(p.costs.gazuava, part_of_percent + random_range(1, 2));
	p.costs.rent = inflation(p.costs.rent, part_of_percent + random_range(6, 10));
	p.costs.medicine = inflation(p.costs.medicine, part_of_percent + random_range(2, 7));
	p.costs.household_expenses = inflation(p.costs.household_expenses, part_of_percent + random_range(1, 4));
	p.costs.sport = inflation(p.costs.sport, part_of_percent + random_range(1, 4));
	p.costs.education = inflation(p.costs.education, part_of_percent + random_range(1, 5));
	p.costs.internet = inflation(p.costs.internet, part_of_percent + random_range(1, 2));
	p.costs.clothes = inflation(p.costs.clothes, part_of_percent + random_range(1, 6));
	p.pet.costs = inflation(p.pet.costs, part_of_percent + random_range(3, 6));
	p.car.monthly_cost = inflation(p.car.monthly_cost, part_of_percent + random_range(1, 3));
	p.car.calendar_costs = inflation(p.car.calendar_costs, part_of_percent + random_range(1, 3));
	p.costs.transport = inflation(p.costs.transport, part_of_percent + random_range(1, 5));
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
	const double yearly_rate = 10.5;
	const double monthly_rate_percent = yearly_rate / 12.0; // ~0.875% в месяц
	if (p.has_own_flat == false) {
		rub initial_payment = calc_percent(price_of_own_flat, 20);
		if (p.deposit >= initial_payment) {
			p.has_own_flat = true;
			p.points_of_happiness += 80;
			std::string text1 = p.name + " bought a flat for " + format_money(price_of_own_flat) + "!!!";
			log_event(2, "[HOME]", text1);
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
			std::string text1 = p.name + " paid off the mortgage!!!";
			log_event(2, "[HOME]", text1);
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
	pay_costs(p, p.costs.transport);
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
				std::string text1 = p.name + " got promoted!";
				log_event(2, "[JOB]", text1);
				p.points_of_happiness += 20;
			}
			else if (check_chance(decrease)) {
				p.first_job.salary -= std::llround(p.first_job.salary * random_range(6, 10) / 100.0);
				p.cnt_decrease++;
				std::string text1 = p.name + " got demoted :(";
				log_event(2, "[JOB]", text1);
				p.points_of_happiness -= 25;
			}
		}
	}
}

void try_adopt_pet(person& p) {
	if (p.pet.is_alive == false && check_chance(random_range(30.0 / 12.0, 50.0 / 12.0))) {
		p.pet = create_pet();
		p.pet.is_alive = true;
		rub costs = std::lround(random_range(rubles_to_kopecks(8000), rubles_to_kopecks(20000)));
		p.total_on_pet += costs;
		pay_costs(p, costs);
		p.points_of_happiness += std::lround(random_range(35, 60));
		std::string text1 = p.name + " has new pet. Its name is " + p.pet.name;
		log_event(2, "[PET]", text1);
	}
}

void process_pet_expenses(person& p) {
	if (p.pet.is_alive) {
		pay_costs(p, p.pet.costs);
		p.total_on_pet += p.pet.costs;
		p.points_of_happiness += std::lround(random_range(2, 4));
		if (check_chance(p.pet.rate_of_diseases * p.pet.months / 12)) {
			std::string text1 = p.name + " had a visit to the vet";
			log_event(3, "[VET]", text1);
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
			std::string text1 = p.name + "'s pet " + p.pet.name + " is dead. RIP";
			log_event(2, "[PET]", text1);
		}
	}
}

void persons_pet(person& p) {
	try_adopt_pet(p);
	process_pet_expenses(p);
	update_pet_age(p);
}

void try_buy_car(person& p) {
	if (p.costs.transport == 0) {
		return;
	}
	if (!check_chance(p.wants_to_buy_car)) {
		return;
	}

	car_data target = sedan;
	if (date.month == 1 || date.month == 5 || date.month == 9) {
		target = hatchback;
	}
	else if (date.month == 2 || date.month == 6 || date.month == 10) {
		target = coupe;
	}
	else if (date.month == 3 || date.month == 7 || date.month == 11) {
		target = crossover;
	}

	rub required_deposit = std::llround(target.cost * 1.5);
	if (p.deposit >= required_deposit) {
		p.deposit -= target.cost;
		p.car = target;
		p.costs.transport = 0;
		std::string text1 = p.name + " bought new car: " + p.car.name + " for " + format_money(target.cost);
		log_event(2, "[CAR]", text1);
		p.total_costs += target.cost;
		p.points_of_happiness += 35;
		p.total_on_car += target.cost;
	}
}

void process_car_monthly_costs(person& p) {
	if (p.costs.transport == 0) {
		p.points_of_happiness += 2;
		pay_costs(p, p.car.monthly_cost);
		p.total_on_car += p.car.monthly_cost;
	}
}

void process_car_calendar_costs(person& p) {
	if (p.costs.transport == 0) {
		if (date.month == 10 || date.month == 4) {
			pay_costs(p, p.car.calendar_costs);
			p.total_on_car += p.car.calendar_costs;
		}
	}
}

void process_car_events(person& p) {
	if (p.costs.transport == 0) {
		if (check_chance(accident.chance_to_happen)) {
			if (check_chance(accident.chance_to_dead)) {
				std::string text1 = p.name + " died in the car accident";
				log_event(2, "[LIFE]", text1);
				p.is_alive = false;
				p.status = "Dead";
				return;
			}
			else {
				std::string text1 = p.name + " had a serious car accident";
				log_event(2, "[CAR]", text1);
				pay_costs(p, accident.cost_of_event);
				p.costs.transport = base_transport_cost;
				p.total_on_car += accident.cost_of_event;
				p.car = no_car;
				p.points_of_happiness += accident.lose_points_of_happiness;
				return;
			}
		}
		if (check_chance(punctured_tire.chance_to_happen)) {
			std::string text1 = p.name + "'s car had a " + punctured_tire.name;
			log_event(3, "[CAR]", text1);
			pay_costs(p, punctured_tire.cost_of_event);
			p.total_on_car += punctured_tire.cost_of_event;
			p.points_of_happiness += punctured_tire.lose_points_of_happiness;
		}
		if (check_chance(breaking.chance_to_happen)) {
			std::string text1 = p.name + "'s car had a " + breaking.name;
			log_event(3, "[CAR]", text1);
			pay_costs(p, breaking.cost_of_event);
			p.total_on_car += breaking.cost_of_event;
			p.points_of_happiness += breaking.lose_points_of_happiness;
		}
	}
}

void update_car_state(person& p) {
	if (p.costs.transport != 0) {
		return;
	}
	p.car.month_old++;
	p.car.cost -= std::llround(p.car.cost * 0.007);

	if (p.car.month_old >= 8 * 12) {
		p.deposit += p.car.cost;
		log_event(2, "[CAR]", p.name + " sold " + p.car.name + " for " + format_money(p.car.cost));
		p.car = no_car;
		p.costs.transport = base_transport_cost;
	}
}

void process_car(person& p) {
	try_buy_car(p);
	process_car_events(p);
	if (!p.is_alive) {
		return;
	}
	process_car_calendar_costs(p);
	process_car_monthly_costs(p);
	update_car_state(p);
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
	p.wants_to_buy_car = 15;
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
	p.wants_to_buy_car = 40;
	return p;
}

void update_debt_status(person& p) {
	if (p.savings < 0) {
		pay_costs(p, calc_percent(-p.savings, 20.0 / 12.0));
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
		double yearly_rate = random_range(part_of_percent + 3.0, part_of_percent + 6.0);
		rub percent = calc_percent(p.deposit, yearly_rate / 12.0);
		p.deposit += percent;
		p.total_income += percent;
	}
}

rub calc_net_worth(person& p) {
	rub flat_value = 0;
	if (p.has_own_flat) {
		flat_value = price_of_own_flat;
	}
	else {
		flat_value = 0;
	}
	p.own_flat_value = flat_value;
	p.net_worth = p.savings + p.deposit + flat_value + p.car.cost - p.mortgage;
	return p.net_worth;
}

void process_job_events(person& p) {
	if (!p.has_second_job) {
		if (check_chance(10.0)) { // шанс найти, если нет подработки
			p.has_second_job = true;
			if (p.name == "Vera") {
				p.second_job = tutor;
				std::string text1 = p.name + " found second job: Tutor";
				log_event(2, "[JOB]", text1);
				p.points_of_happiness += 30;
			}
			else {
				p.second_job = freelancer;
				std::string text1 = p.name + " found second job: Freelancer";
				log_event(2, "[JOB]", text1);
				p.points_of_happiness += 30;
			}
		}
	}
	else if (check_chance(12.0 / 12.0)) { // шанс потерять, если подработка есть
		p.cnt_of_losing_second_job++;
		p.has_second_job = false;
		p.points_of_happiness -= 20;
		p.second_job = none;
		std::string text1 = p.name + " lost second job :(";
		log_event(2, "[JOB]", text1);
	}

	if (!p.has_first_job) {
		if (check_chance(40.0)) { // шанс найти, если нет основной работы
			p.has_first_job = true;
			if (p.name == "Vera") {
				p.first_job = manager;
				std::string text1 = p.name + " found first job: Manager";
				log_event(2, "[JOB]", text1);
				p.points_of_happiness += 50;
			}
			else {
				p.first_job = reporter;
				std::string text1 = p.name + " found first job: Reporter";
				log_event(2, "[JOB]", text1);
				p.points_of_happiness += 50;
			}
		}
	}
	else if (check_chance(8.0 / 12.0)) { // шанс потерять, если основная работа есть
		p.cnt_of_losing_first_job++;
		p.has_first_job = false;
		p.points_of_happiness -= 40;
		p.first_job = none;
		std::string text1 = p.name + " lost first job :(";
		log_event(2, "[JOB]", text1);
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
		process_car(p);
		if (!p.is_alive) return;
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
		p.safety_net = (p.costs.food + p.costs.rent + p.costs.utilities + p.costs.household_expenses + p.costs.for_mortage + p.costs.transport + p.car.monthly_cost) * 5;
		process_deposit(p);
		update_debt_status(p);
		index_salary(p.first_job);
		index_salary(p.second_job);
		p.points_of_happiness += 2;
		p.costs.unexpected_costs = 0;
		process_job_events(p);
	}
}

void end_of_the_year(person& p) {
	std::string text = "Unemployed";
	if (p.has_first_job && p.has_second_job) {
		text = p.first_job.name + " + " + p.second_job.name;
	}
	if (p.has_first_job && !p.has_second_job) {
		text = p.first_job.name;
	}
	if (!p.has_first_job && p.has_second_job) {
		text = p.second_job.name;
	}
	if (calc_net_worth(p) >= 0) {
		std::cout << GRAY << "| " << RESET << std::setw(6) << p.name << "(" << p.age << ")" << GRAY << " | " << RESET
			<< "Net Worth: " << GREEN << std::setw(20) << format_money(calc_net_worth(p)) << RESET << GRAY << " | " << RESET << std::left << std::setw(32) << text << std::endl;
	}
	else {
		std::cout << GRAY << "| " << RESET << std::setw(6) << p.name << "(" << p.age << ")" << GRAY << " | " << RESET
			<< "Net Worth: " << RED << std::setw(20) << format_money(calc_net_worth(p)) << RESET << GRAY << " | " << RESET << std::left << std::setw(32) << text << std::endl;
	}
}

void print_yearly_checkpoint(person& p1, person& p2) {
	if (log_mode >= 2) {
		std::cout << std::left << GRAY << std::setw(9) << "Year End" << RESET;
		end_of_the_year(p1);
		std::cout << std::left << std::setw(9) << " ";
		end_of_the_year(p2);
	}
}

void print_table_divider() {
	std::cout << "+------------------------" << "+------------------------" << "+------------------------" << "+----------------------------------------+" << std::endl;
}

void print_table_section(const std::string& title) {
	std::string long_title = " --- " + title + " ---";
	std::cout << "|" << BOLD << CYAN << std::setw(24) << long_title << RESET << "|" << std::setw(24) << " " << "|" << std::setw(24) << " " << "| " << std::setw(39) << " " << "|" << std::endl;
}

void print_table_row(const std::string& label, const std::string& val1, const std::string& val2, const std::string& diff) {
	if (!val1.empty() && val1[0] == '-') {
		std::cout << "| " << std::setw(22) << label << " |" << std::right << RED << std::setw(23) << val1 << RESET << " |";
	}
	if (!val1.empty() && val1[0] != '-') {
		std::cout << "| " << std::setw(22) << label << " |" << std::right << std::setw(23) << val1 << " |";
	}
	if (!val2.empty() && val2[0] == '-') {
		std::cout << RED << std::setw(23) << val2 << RESET << " | " << std::left << std::setw(39 + 9) << diff << "|" << std::endl;
	}
	if (!val2.empty() && val2[0] != '-') {
		std::cout << std::setw(23) << val2 << " | " << std::left << std::setw(39 + 9) << diff << "|" << std::endl;
	}
}

std::string format_money_diff(const person& p1, const person& p2, rub v1, rub v2) {
	if (v1 == v2) {
		return GRAY + "Tie" + RESET;
	}
	else if (v1 > v2) {
		if (v2 <= 0) {
			return CYAN + p1.name + RESET + " (" + format_money(v1 - v2) + ")";
		}
		else {
			long long diff_percent = std::llround(static_cast<double>(v1 - v2) / v2 * 100);
			return CYAN + p1.name + RESET + " (" + format_money(v1 - v2) + ", +" + std::to_string(diff_percent) + "%)";
		}
	}
	else {
		if (v1 <= 0) {
			return MAGENTA + p2.name + RESET + " (" + format_money(v2 - v1) + ")";
		}
		else {
			long long diff_percent = std::llround(static_cast<double>(v2 - v1) / v1 * 100);
			return MAGENTA + p2.name + RESET + " (" + format_money(v2 - v1) + ", +" + std::to_string(diff_percent) + "%)";
		}
	}
}

std::string format_int_diff(const person& p1, const person& p2, rub v1, rub v2) {
	if (v1 == v2) {
		return GRAY + "Tie" + RESET;
	}
	else if (v1 > v2) {
		if (v2 <= 0) {
			return CYAN + p1.name + RESET + " (" + std::to_string(v1 - v2) + ")";
		}
		else {
			long long diff_percent = std::llround(static_cast<double>(v1 - v2) / v2 * 100);
			return CYAN + p1.name + RESET + " (" + std::to_string(v1 - v2) + ", +" + std::to_string(diff_percent) + "%)";
		}
	}
	else {
		if (v1 <= 0) {
			return MAGENTA + p2.name + RESET + " (" + std::to_string(v2 - v1) + ")";
		}
		else {
			long long diff_percent = std::llround(static_cast<double>(v2 - v1) / v1 * 100);
			return MAGENTA + p2.name + RESET + " (" + std::to_string(v2 - v1) + ", +" + std::to_string(diff_percent) + "%)";
		}
	}
}

std::string format_one_fraction_two(const person& p, int v1, int v2) {
	return std::to_string(v1) + " / " + std::to_string(v2);
}

void print_final_table(person& p1, person& p2) {
	print_table_divider();
	std::string str1 = " " + p1.name + ": " + p1.status + ", age " + std::to_string(p1.age);
	std::string str2 = " " + p2.name + ": " + p2.status + ", age " + std::to_string(p2.age);
	std::cout << "|" << std::left << BOLD << CYAN << std::setw(24) << " METRIC" << RESET << "|" << std::setw(24) << str1 << "|" << std::setw(24) << str2 << "|" << BOLD << CYAN << std::setw(40) << " DIFFERENCE" << RESET << "|" << std::endl;
	print_table_divider();
	print_table_section("ASSETS");
	print_table_row("Net Worth", format_money(p1.net_worth), format_money(p2.net_worth), format_money_diff(p1, p2, p1.net_worth, p2.net_worth));
	print_table_row("Card Balance", format_money(p1.savings), format_money(p2.savings), format_money_diff(p1, p2, p1.savings, p2.savings));
	print_table_row("Deposit", format_money(p1.deposit), format_money(p2.deposit), format_money_diff(p1, p2, p1.deposit, p2.deposit));
	print_table_row("Own Flat Value", format_money(p1.own_flat_value), format_money(p2.own_flat_value), format_money_diff(p1, p2, p1.own_flat_value, p2.own_flat_value));
	print_table_row("Own Car Value", format_money(p1.car.cost), format_money(p2.car.cost), format_money_diff(p1, p2, p1.car.cost, p2.car.cost));
	print_table_row("Remaining Mortgage", format_money(p1.mortgage), format_money(p2.mortgage), format_money_diff(p1, p2, p1.mortgage, p2.mortgage));
	print_table_row("Min Balance", format_money(p1.min_savings), format_money(p2.min_savings), format_money_diff(p1, p2, p1.min_savings, p2.min_savings));
	print_table_divider();
	print_table_section("CASH FLOW");
	print_table_row("Total Income", format_money(p1.total_income), format_money(p2.total_income), format_money_diff(p1, p2, p1.total_income, p2.total_income));
	print_table_row("Total Expenses", format_money(p1.total_costs), format_money(p2.total_costs), format_money_diff(p1, p2, p1.total_costs, p2.total_costs));
	print_table_row("Taxes Paid", format_money(p1.costs.total_taxes), format_money(p2.costs.total_taxes), format_money_diff(p1, p2, p1.costs.total_taxes, p2.costs.total_taxes));
	print_table_row("Spent on Car", format_money(p1.total_on_car), format_money(p2.total_on_car), format_money_diff(p1, p2, p1.total_on_car, p2.total_on_car));
	print_table_row("Spent on Clothes", format_money(p1.total_on_clothes), format_money(p2.total_on_clothes), format_money_diff(p1, p2, p1.total_on_clothes, p2.total_on_clothes));
	print_table_row("Spent on Pets", format_money(p1.total_on_pet), format_money(p2.total_on_pet), format_money_diff(p1, p2, p1.total_on_pet, p2.total_on_pet));
	print_table_divider();
	print_table_section("LIFE STATS");
	print_table_row("Happiness", std::to_string(p1.points_of_happiness), std::to_string(p2.points_of_happiness), format_int_diff(p1, p2, p1.points_of_happiness, p2.points_of_happiness));
	print_table_row("Raises / Demotions", format_one_fraction_two(p1, p1.cnt_raises, p1.cnt_decrease), format_one_fraction_two(p2, p2.cnt_raises, p2.cnt_decrease), GRAY + "-" + RESET);
	print_table_row("Job Losses (1st / 2nd)", format_one_fraction_two(p1, p1.cnt_of_losing_first_job, p1.cnt_of_losing_second_job), format_one_fraction_two(p2, p2.cnt_of_losing_first_job, p2.cnt_of_losing_second_job), GRAY + "-" + RESET);
	print_table_row("Illnesses", std::to_string(p1.cnt_disease), std::to_string(p2.cnt_disease), format_int_diff(p1, p2, p1.cnt_disease, p2.cnt_disease));
	print_table_row("Months in Debt", std::to_string(p1.month_in_debt), std::to_string(p2.month_in_debt), format_int_diff(p1, p2, p1.month_in_debt, p2.month_in_debt));
	print_table_divider();
}

int main()
{
	choose_log_mod();
	person vera = create_vera();
	person anton = create_anton();

	int total_months = 25 * 12;
	for (int step = 0; step < total_months; step++) {
		print_year_header();
		check_crisis();
		simulate_month(vera);
		simulate_month(anton);
		apply_global_inflation();

		if (date.month == 12) {
			index_salary(manager);
			index_salary(reporter);
			index_salary(tutor);
			index_salary(freelancer);
			print_yearly_checkpoint(vera, anton);
			std::cout << std::endl;
		}
		next_month();
	}
	calc_net_worth(vera);
	calc_net_worth(anton);
	print_final_table(vera, anton);
	return 0;
}