#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>
#include <random>
#include <iomanip>


using RUB = long long; // храним в копейках, чтобы избежать погрешностей


std::vector<std::string> month_name = {
	"January", "February", "March", "April", "May", "June","July", "August", "September", "October", "November", "December"
};


double part_of_percent = 4;


struct simDate {
	int year = 2026;
	int month = 1;
	bool crisis = false;
};


simDate date;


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
	else if (tag == "[HOME]" || tag == "[CAR]" || tag == "[PVZ]") {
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


int numbers_of_simulations = 0;


void choose_log_mod() {
	int prom_log_mode;
	std::cout << "Choose log mod:" << std::endl;
	std::cout << "1 - Summary table only" << std::endl;
	std::cout << "2 - Key milestones + table" << std::endl;
	std::cout << "3 - Full chronicle + table" << std::endl;
	std::cout << "4 - A/B test of n-years simulation + summary table" << std::endl;
	std::cin >> prom_log_mode;
	if (prom_log_mode == 1) {
		log_mode = 1;
	}
	else if (prom_log_mode == 3) {
		log_mode = 3;
	}
	else if (prom_log_mode == 4) {
		log_mode = -1;
		std::cout << "Numbers of simulations: ";
		std::cin >> numbers_of_simulations;
		std::cout << std::endl;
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


RUB calc_percent(RUB amount, double percent) {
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


RUB inflation(RUB amount, double max_yearly_percent) {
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
		date.crisis = true;
		return true;
	}
	date.crisis = false;
	return false;
}


RUB rubles_to_kopecks(RUB rubles) {
	RUB kopecks = rubles * 100;
	return kopecks;
}


RUB price_of_own_flat = rubles_to_kopecks(5500000); // цена за 1-2 комнатную кв


std::string format_money(RUB amount) {
	bool is_negative = false;
	if (amount < 0) {
		is_negative = true;
		amount = -amount;
	}
	RUB rubles = amount / 100;
	RUB kopecks = amount % 100;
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


struct pvzBrandData {
	std::string name = "";
	RUB startup_cost = 0;
	double commission_rate = 0.0;
	double recognition_factor = 1.0;
	double fine_multiplier = 1.0;
	RUB startup_support_per_month = 0;
	int support_months = 0;
	RUB fine = rubles_to_kopecks(25000);
};


pvzBrandData create_ozon_brand() {
	pvzBrandData brand;
	brand.name = "Ozon";
	brand.startup_cost = rubles_to_kopecks(600000);
	brand.commission_rate = 5.0;
	brand.recognition_factor = 1.0;
	brand.fine_multiplier = 1.0;
	brand.startup_support_per_month = rubles_to_kopecks(65000);
	brand.support_months = 6;
	return brand;
}


pvzBrandData create_wb_brand() {
	pvzBrandData brand;
	brand.name = "Wildberries";
	brand.startup_cost = rubles_to_kopecks(750000);
	brand.commission_rate = 4.4;
	brand.recognition_factor = 1.25; // выше трафик, но жёстче штрафы и ниже процент
	brand.fine_multiplier = 1.5;
	brand.startup_support_per_month = rubles_to_kopecks(50000);
	brand.support_months = 3;
	return brand;
}


pvzBrandData create_yandex_brand() {
	pvzBrandData brand;
	brand.name = "Yandex Market";
	brand.startup_cost = rubles_to_kopecks(450000);
	brand.commission_rate = 5.0;
	brand.recognition_factor = 0.95; // ниже вход и мягче штрафы, но меньше поток заказов
	brand.fine_multiplier = 0.7;
	brand.startup_support_per_month = rubles_to_kopecks(75000);
	brand.support_months = 6;
	return brand;
}


std::vector<pvzBrandData> pvz_brands = { create_ozon_brand(), create_wb_brand(), create_yandex_brand() };


struct pvzLocationData {
	std::string name = "";
	RUB monthly_rent = 0;
	RUB max_monthly_turnover = 0; // потолок оборота товаров через точку на пике раскрутки
	RUB base_staff_payroll = 0;
	RUB base_utilities_and_supplies = 0;
	int ramp_up_months = 6; // за сколько месяцев точка выходит на полную мощность
	double competitor_chance = 0.0; // месячный шанс появления конкурента рядом (в %)
};


pvzLocationData create_sleeping_district() {
	pvzLocationData location;
	location.name = "Sleeping District";
	location.monthly_rent = rubles_to_kopecks(65000);
	location.max_monthly_turnover = rubles_to_kopecks(4600000);
	location.base_staff_payroll = rubles_to_kopecks(85000);
	location.base_utilities_and_supplies = rubles_to_kopecks(15000);
	location.ramp_up_months = 6;
	location.competitor_chance = 1.2;
	return location;
}


pvzLocationData create_high_traffic_street() {
	pvzLocationData location;
	location.name = "High-Traffic Street";
	location.monthly_rent = rubles_to_kopecks(110000);
	location.max_monthly_turnover = rubles_to_kopecks(6400000);
	location.base_staff_payroll = rubles_to_kopecks(100000);
	location.base_utilities_and_supplies = rubles_to_kopecks(20000);
	location.ramp_up_months = 4;// раскручивается быстро, но высокая аренда и конкуренция
	location.competitor_chance = 2.5;
	return location;
}


pvzLocationData create_new_residential_complex() {
	pvzLocationData location;
	location.name = "New Residential Complex";
	location.monthly_rent = rubles_to_kopecks(45000);
	location.max_monthly_turnover = rubles_to_kopecks(4000000);
	location.base_staff_payroll = rubles_to_kopecks(80000);
	location.base_utilities_and_supplies = rubles_to_kopecks(13000);
	location.ramp_up_months = 9;// долго заселяется, но дешёвый старт и мало конкурентов
	location.competitor_chance = 0.7;
	return location;
}


std::vector<pvzLocationData> pvz_locations = { create_sleeping_district(), create_high_traffic_street(), create_new_residential_complex() };


RUB average_transaction_value = rubles_to_kopecks(1500);


struct pvzData {
	std::string brand_name = "";
	double commission_rate = 0;
	double recognition_factor = 0;
	double fine_multiplier = 0;
	RUB startup_support_per_month = 0;
	int support_months = 0;
	RUB fine = rubles_to_kopecks(25000);
	std::string location_name = "";
	RUB monthly_rent = 0;
	RUB max_monthly_turnover = 0;
	RUB base_staff_payroll = 0;
	RUB base_utilities_and_supplies = 0;
	int ramp_up_months = 0;
	double competitor_chance = 0;
	int month_of_pvz = 0;
	double rate = 5;
	RUB cnt_of_minuses = 0;
	RUB total_income = 0;
	RUB total_costs = 0;
	RUB income_data_per_month = 0;
	RUB costs_data_per_month = 0;
	RUB income_now = 0;
	double rating = 0;
	int cnt_ratings = 0;
};


struct carData {
	RUB monthly_cost = 0;
	std::string name = "";
	RUB cost = rubles_to_kopecks(0);
	int month_old = 0;
	RUB calendar_costs = 0;
};


carData create_no_car() {
	carData car;
	car.name = "";
	car.monthly_cost = rubles_to_kopecks(0);
	car.cost = rubles_to_kopecks(0);
	car.calendar_costs = rubles_to_kopecks(0);
	return car;
}


carData create_hatchback() {
	carData car;
	car.name = "Hatchback";
	car.monthly_cost = rubles_to_kopecks(10000);
	car.cost = rubles_to_kopecks(1500000);
	car.calendar_costs = rubles_to_kopecks(15000);
	return car;
}


carData create_crossover() {
	carData car;
	car.name = "Crossover";
	car.monthly_cost = rubles_to_kopecks(13000);
	car.cost = rubles_to_kopecks(2200000);
	car.calendar_costs = rubles_to_kopecks(20000);
	return car;
}


carData create_coupe() {
	carData car;
	car.name = "Coupe";
	car.monthly_cost = rubles_to_kopecks(16000);
	car.cost = rubles_to_kopecks(2800000);
	car.calendar_costs = rubles_to_kopecks(25000);
	return car;
}


carData create_sedan() {
	carData car;
	car.name = "Sedan";
	car.monthly_cost = rubles_to_kopecks(12000);
	car.cost = rubles_to_kopecks(1900000);
	car.calendar_costs = rubles_to_kopecks(18000);
	return car;
}


carData no_car = create_no_car();
carData hatchback = create_hatchback();
carData crossover = create_crossover();
carData coupe = create_coupe();
carData sedan = create_sedan();


struct carEventData {
	std::string name = "";
	double chance_to_happen = 0;
	double chance_to_dead = 0;
	int lose_points_of_happiness = 0;
	RUB cost_of_event = 0;
};


carEventData create_accident() {
	carEventData car_accident;
	car_accident.name = "Accident";
	car_accident.chance_to_happen = 0.08;
	car_accident.chance_to_dead = 3.0;
	car_accident.lose_points_of_happiness = -35;
	car_accident.cost_of_event = rubles_to_kopecks(120000);
	return car_accident;
}


carEventData create_punctured_tire() {
	carEventData car_accident;
	car_accident.name = "Punctured tire";
	car_accident.chance_to_happen = 1.0;
	car_accident.chance_to_dead = 0;
	car_accident.lose_points_of_happiness = -5;
	car_accident.cost_of_event = rubles_to_kopecks(5000);
	return car_accident;
}


carEventData create_breaking() {
	carEventData car_accident;
	car_accident.name = "Breaking";
	car_accident.chance_to_happen = 0.8;
	car_accident.chance_to_dead = 0;
	car_accident.lose_points_of_happiness = -12;
	car_accident.cost_of_event = rubles_to_kopecks(25000);
	return car_accident;
}


carEventData breaking = create_breaking();
carEventData punctured_tire = create_punctured_tire();
carEventData accident = create_accident();


struct jobData {
	std::string name = "";
	RUB salary = rubles_to_kopecks(0);
	double salary_index = 1;
	double bonus_rate = 0;
	RUB bonus = 0;
};


jobData create_manager() {
	jobData job;
	job.name = "Manager";
	job.salary = rubles_to_kopecks(65000);
	job.bonus_rate = 0.35;
	job.salary_index = random_range(1.12, 1.15);
	return job;
}


jobData create_reporter() {
	jobData job;
	job.name = "Reporter";
	job.salary = rubles_to_kopecks(85000);
	job.bonus_rate = 0.30;
	job.salary_index = random_range(1.12, 1.15);
	return job;
}


jobData create_tutor() {
	jobData job;
	job.name = "Tutor";
	job.salary = rubles_to_kopecks(25000);
	job.salary_index = random_range(1.11, 1.14);
	return job;
}


jobData create_freelancer() {
	jobData job;
	job.name = "Freelancer";
	job.salary = rubles_to_kopecks(15000);
	job.salary_index = random_range(1.11, 1.14);
	return job;
}


jobData create_none() {
	jobData job;
	job.name = "None";
	job.salary = rubles_to_kopecks(0);
	return job;
}


jobData manager = create_manager();
jobData reporter = create_reporter();
jobData tutor = create_tutor();
jobData freelancer = create_freelancer();
jobData none = create_none();

std::vector<std::string> pet_names = {
	"Galaxy Destroyer", "Man-Eater", "Anchovy", "Max Verstappen", "Crime Boss", "Marcy", "Lord of the Void", "Dark Prince", "Eminem", "Batman",
	"Nuclear Reactor", "Thanos", "Gremlin", "Sardine", "Mayonnaise", "Ankle Biter", "Arthur", "Reaper", "Pickles", "Gleb", "Doom Slayer"
};


struct petData {
	bool is_alive = false;
	std::string name = "";
	RUB costs = 0;
	int month_to_live = 0;
	double rate_of_diseases = 0;
	int months = 0;
};


petData create_pet() {
	petData pet;
	pet.costs = random_range(rubles_to_kopecks(3000), rubles_to_kopecks(8000));
	pet.name = pet_names[std::lround(random_range(0, pet_names.size() - 1))];
	pet.month_to_live = std::lround(random_range(5 * 12, 20 * 12));
	pet.rate_of_diseases = random_range(5, 15) / 12;
	pet.months = 0;
	return pet;
}


RUB base_transport_cost = rubles_to_kopecks(3500);


struct costsData {
	RUB food = 0;// сумма за еду
	RUB vegatebles = 0;
	RUB meat = 0;
	RUB sweets = 0;
	RUB gazuava = 0;// на приколюхи
	RUB utilities = 0;// сумма за ЖКХ + интернет
	RUB jkh = 0;// ЖКХ
	RUB internet = 0;
	RUB medicine = 0;
	RUB education = 0;
	RUB sport = 0;
	RUB yearly_taxes = 0;// НДФЛ, уплаченный за текущий год
	RUB yearly_deductible_expenses = 0;// траты на медицину, спорт и учёбу за текущий год
	RUB rent = 0;// аренда квартиры
	RUB household_expenses = 0;// содержание дома в чистоте
	RUB taxes = 0;
	RUB clothes = 0;
	RUB unexpected_costs = 0;
	RUB for_mortage = 0;
	RUB transport = base_transport_cost;
};


struct unexpectedCostsData {
	RUB cost = 0;
	int points_of_happiness = 0;
	double chance_to_happen = 0;
	std::string name = "";
};


unexpectedCostsData create_broken_phone() {
	unexpectedCostsData u;
	u.cost = random_range(rubles_to_kopecks(5000), rubles_to_kopecks(15000));
	u.points_of_happiness = -25;
	u.chance_to_happen = random_range(0.5, 1.5);
	u.name = "Phone was broken";
	return u;
}


unexpectedCostsData create_broken_household_appliances() {// бытовая техника
	unexpectedCostsData u;
	u.cost = random_range(rubles_to_kopecks(10000), rubles_to_kopecks(35000));
	u.points_of_happiness = -40;
	u.chance_to_happen = random_range(0.5, 1.5);
	u.name = "Household appliances broke down";
	return u;
}


unexpectedCostsData create_friends_invited_to_event() {
	unexpectedCostsData u;
	u.cost = random_range(rubles_to_kopecks(5000), rubles_to_kopecks(20000));
	u.points_of_happiness = 35;
	u.chance_to_happen = random_range(2.0, 4.0);
	u.name = "Friends invited to event";
	return u;
}


void chance_of_unexpected_costs(unexpectedCostsData& u, double min, double max) {
	u.chance_to_happen = random_range(min, max);
}


unexpectedCostsData broken_phone = create_broken_phone();
unexpectedCostsData broken_household_appliances = create_broken_household_appliances();
unexpectedCostsData friends_invited_to_event = create_friends_invited_to_event();


void change_chance_of_unexpected_costs() {
	chance_of_unexpected_costs(broken_phone, 0.5, 1.5);
	chance_of_unexpected_costs(broken_household_appliances, 0.5, 1.5);
	chance_of_unexpected_costs(friends_invited_to_event, 2.0, 4.0);
}


struct diseaseData {
	double chance_to_death = 0;
	double chance_to_heal = 0;
	RUB costs_to_heal_per_month = 0;
	std::string name = "";
	int points_of_happiness = 0;
	double fall_sick = 0;
	bool is_sick = false;
};


diseaseData create_caries() {
	diseaseData disease;
	disease.fall_sick = 1.0;
	disease.chance_to_death = 0;
	disease.chance_to_heal = random_range(85, 95);
	disease.costs_to_heal_per_month = random_range(rubles_to_kopecks(5000), rubles_to_kopecks(15000));
	disease.points_of_happiness = -15;
	disease.name = "Caries";
	return disease;
}


diseaseData create_cold() {
	diseaseData disease;
	disease.fall_sick = 2.0;
	disease.chance_to_death = 0;
	disease.chance_to_heal = random_range(90, 98);
	disease.costs_to_heal_per_month = random_range(rubles_to_kopecks(500), rubles_to_kopecks(2000));
	disease.points_of_happiness = -5;
	disease.name = "Cold";
	return disease;
}


diseaseData create_respiratory_tract_infection() {
	diseaseData disease;
	disease.fall_sick = 0.1;
	disease.chance_to_death = random_range(0.0, 0.05);
	disease.chance_to_heal = random_range(75, 85);
	disease.costs_to_heal_per_month = random_range(rubles_to_kopecks(3000), rubles_to_kopecks(8000));
	disease.points_of_happiness = -15;
	disease.name = "Respiratory tract infection";
	return disease;
}


diseaseData create_headache() {
	diseaseData disease;
	disease.fall_sick = 1.5;
	disease.chance_to_death = 0;
	disease.chance_to_heal = random_range(90, 98);
	disease.costs_to_heal_per_month = random_range(rubles_to_kopecks(300), rubles_to_kopecks(1500));
	disease.points_of_happiness = -3;
	disease.name = "Headache";
	return disease;
}


diseaseData create_stroke() {
	diseaseData disease;
	disease.fall_sick = 0.01;
	disease.chance_to_death = random_range(20, 35);
	disease.chance_to_heal = random_range(70, 85);
	disease.costs_to_heal_per_month = random_range(rubles_to_kopecks(15000), rubles_to_kopecks(35000));
	disease.points_of_happiness = -50;
	disease.name = "Stroke";
	return disease;
}


void chances_of_diseases(diseaseData& disease, double fall_sick_min, double fall_sick_max, double death_min, double death_max, double heal_min, double heal_max) {
	disease.fall_sick = random_range(fall_sick_min, fall_sick_max);
	disease.chance_to_death = random_range(death_min, death_max);
	disease.chance_to_heal = random_range(heal_min, heal_max);
}


diseaseData caries = create_caries();
diseaseData cold = create_cold();
diseaseData respiratory_tract_infection = create_respiratory_tract_infection();
diseaseData headache = create_headache();
diseaseData stroke = create_stroke();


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


struct statsData {
	RUB total_income = 0;
	RUB total_costs = 0;
	RUB min_savings = 0;
	bool has_been_in_debt = false;
	RUB total_on_clothes = 0;
	double cnt_raises = 0;
	double cnt_decrease = 0;
	bool is_alive = true;
	std::string status = "Alive";
	int points_of_happiness = 0;
	double cnt_disease = 0;
	RUB total_taxes = 0;
	RUB total_on_car = 0;
	RUB total_on_pet = 0;
	double cnt_of_losing_first_job = 0;
	double cnt_of_losing_second_job = 0;
	double month_in_debt = 0;
};


struct personData {
	std::string name;
	int age = 25;
	RUB savings = 0;
	RUB deposit = 0;
	costsData costs;
	jobData first_job;
	jobData second_job;
	RUB sum_salary_per_year = 0;
	int chance_to_raise = 0;
	int chance_to_decrease = 0;
	RUB refund = 0;
	sick is_sick;
	bool wants_mortage = false;
	RUB safety_net = 0; //финансовая подушка безопасности
	RUB mortgage = 0;
	bool has_own_flat = false;
	RUB net_worth = 0;
	bool has_first_job = false;
	bool has_second_job = false;
	petData pet;
	RUB own_flat_value = 0;
	carData car;
	int wants_to_buy_car = 0;
	statsData stats;
	int max_pvz_cnt = 0;
	int now_pvz = 0;
	std::vector <pvzData> pvz;
	RUB all_income_data = 0;
	int cnt_of_flats = 0;
};


personData create_average_vera() {
	personData average_vera;
	average_vera.name = "Vera";
	return average_vera;
}


personData create_average_anton() {
	personData average_anton;
	average_anton.name = "Anton";
	return average_anton;
}


void process_unexpected_costs(personData& person) {
	if (!person.stats.is_alive) return;
	if (check_chance(broken_phone.chance_to_happen) == true) {
		person.costs.unexpected_costs += broken_phone.cost;
		person.stats.points_of_happiness += broken_phone.points_of_happiness;
		std::string text1 = person.name + "'s " + broken_phone.name;
		log_event(3, "[EVENT]", text1);
	}
	if (check_chance(friends_invited_to_event.chance_to_happen) == true) {
		person.costs.unexpected_costs += friends_invited_to_event.cost;
		person.stats.points_of_happiness += friends_invited_to_event.points_of_happiness;
		std::string text1 = person.name + "'s " + friends_invited_to_event.name;
		log_event(3, "[EVENT]", text1);
	}
	if (check_chance(broken_household_appliances.chance_to_happen) == true) {
		person.costs.unexpected_costs += broken_household_appliances.cost;
		person.stats.points_of_happiness += broken_household_appliances.points_of_happiness;
		std::string text1 = person.name + "'s " + broken_household_appliances.name;
		log_event(3, "[EVENT]", text1);
	}
}


bool is_sick(personData& person, const diseaseData& disease) {
	if (check_chance(disease.fall_sick) == true) {
		person.stats.cnt_disease++;
		std::string text1 = person.name + " fell ill with: " + disease.name;
		log_event(3, "[MED]", text1);
		if (check_chance(disease.chance_to_death) == true) {
			std::string text2 = person.name + " passed away :(";
			log_event(2, "[LIFE]", text2);
			person.stats.is_alive = false;
			person.stats.status = "Dead";
		}
		else {
			person.stats.points_of_happiness += disease.points_of_happiness;
		}
		return true;
	}
	else {
		return false;
	}
}


void check_health(personData& person) {
	person.all_income_data = 0;
	if (person.stats.is_alive == true) {
		person.stats.points_of_happiness += 2;
		if (person.is_sick.is_caries == false) {
			if (is_sick(person, caries) == true) {
				person.is_sick.is_caries = true;
			}
		}
		else if (check_chance(caries.chance_to_heal) == true) {
			person.is_sick.is_caries = false;
			std::string text1 = person.name + " recovered from: " + caries.name;
			log_event(3, "[MED]", text1);
			person.stats.points_of_happiness += 10;
		}
	}

	if (person.stats.is_alive == true) {
		if (person.is_sick.is_respiratory_tract_infection == false) {
			if (is_sick(person, respiratory_tract_infection) == true) {
				person.is_sick.is_respiratory_tract_infection = true;
			}
		}
		else if (check_chance(respiratory_tract_infection.chance_to_heal) == true) {
			person.is_sick.is_respiratory_tract_infection = false;
			std::string text1 = person.name + " recovered from: " + respiratory_tract_infection.name;
			log_event(3, "[MED]", text1);
			person.stats.points_of_happiness += 10;
		}
	}

	if (person.stats.is_alive == true) {
		if (person.is_sick.is_cold == false) {
			if (is_sick(person, cold) == true) {
				person.is_sick.is_cold = true;
			}
		}
		else if (check_chance(cold.chance_to_heal) == true) {
			person.is_sick.is_cold = false;
			std::string text1 = person.name + " recovered from: " + cold.name;
			log_event(3, "[MED]", text1);
			person.stats.points_of_happiness += 10;
		}
	}

	if (person.stats.is_alive == true) {
		if (person.is_sick.is_headache == false) {
			if (is_sick(person, headache) == true) {
				person.is_sick.is_headache = true;
			}
		}
		else if (check_chance(headache.chance_to_heal) == true) {
			person.is_sick.is_headache = false;
			std::string text1 = person.name + " recovered from: " + headache.name;
			log_event(3, "[MED]", text1);
			person.stats.points_of_happiness += 10;
		}
	}

	if (person.stats.is_alive == true) {
		if (person.is_sick.is_stroke == false) {
			if (is_sick(person, stroke) == true) {
				person.is_sick.is_stroke = true;
			}
		}
		else if (check_chance(stroke.chance_to_heal) == true) {
			person.is_sick.is_stroke = false;
			std::string text1 = person.name + " recovered from: " + stroke.name;
			log_event(3, "[MED]", text1);
			person.stats.points_of_happiness += 10;
		}
	}
}


void inflation_of_unexpected_cost(unexpectedCostsData& unexpected_costs, double min, double max) {
	unexpected_costs.cost = inflation(unexpected_costs.cost, part_of_percent + random_range(min, max));
}


void inflation_of_disease(diseaseData& disease, double min, double max) {
	disease.costs_to_heal_per_month = inflation(disease.costs_to_heal_per_month, part_of_percent + random_range(min, max));
}


void apply_global_inflation() {
	average_transaction_value = inflation(average_transaction_value, part_of_percent + random_range(4, 8));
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
	for (auto& i : pvz_brands) {
		i.startup_cost = inflation(i.startup_cost, part_of_percent + random_range(3, 7));
		i.startup_support_per_month = inflation(i.startup_support_per_month, part_of_percent + random_range(2, 5));
		i.fine = inflation(i.fine, part_of_percent + random_range(2, 6));
	}
	for (auto& i : pvz_locations) {
		i.monthly_rent = inflation(i.monthly_rent, part_of_percent + random_range(4, 8));
		i.max_monthly_turnover = inflation(i.max_monthly_turnover, part_of_percent + random_range(4, 8));
		i.base_staff_payroll = inflation(i.base_staff_payroll, part_of_percent + random_range(4, 8));
		i.base_utilities_and_supplies = inflation(i.base_utilities_and_supplies, part_of_percent + random_range(3, 6));
	}
}


void apply_monthly_inflation(personData& person) {
	if (!person.stats.is_alive) return;
	person.costs.vegatebles = inflation(person.costs.vegatebles, part_of_percent + random_range(1, 3));
	person.costs.meat = inflation(person.costs.meat, part_of_percent + random_range(2, 6));
	person.costs.sweets = inflation(person.costs.sweets, part_of_percent + random_range(3, 8));
	person.costs.gazuava = inflation(person.costs.gazuava, part_of_percent + random_range(1, 2));
	person.costs.rent = inflation(person.costs.rent, part_of_percent + random_range(6, 10));
	person.costs.medicine = inflation(person.costs.medicine, part_of_percent + random_range(2, 7));
	person.costs.household_expenses = inflation(person.costs.household_expenses, part_of_percent + random_range(1, 4));
	person.costs.sport = inflation(person.costs.sport, part_of_percent + random_range(1, 4));
	person.costs.education = inflation(person.costs.education, part_of_percent + random_range(1, 5));
	person.costs.internet = inflation(person.costs.internet, part_of_percent + random_range(1, 2));
	person.costs.clothes = inflation(person.costs.clothes, part_of_percent + random_range(1, 6));
	person.pet.costs = inflation(person.pet.costs, part_of_percent + random_range(3, 6));
	person.car.monthly_cost = inflation(person.car.monthly_cost, part_of_percent + random_range(1, 3));
	person.car.calendar_costs = inflation(person.car.calendar_costs, part_of_percent + random_range(1, 3));
	person.costs.transport = inflation(person.costs.transport, part_of_percent + random_range(1, 5));
	for (auto& pvz_info : person.pvz) {
		for (auto& branf_of_pvz : pvz_brands) {
			if (pvz_info.brand_name == branf_of_pvz.name) {
				pvz_info.startup_support_per_month = branf_of_pvz.startup_support_per_month;
				pvz_info.fine = branf_of_pvz.fine;
			}
		}
		for (auto& location_of_pvz : pvz_locations) {
			if (pvz_info.location_name == location_of_pvz.name) {
				pvz_info.monthly_rent = location_of_pvz.monthly_rent;
				pvz_info.max_monthly_turnover = location_of_pvz.max_monthly_turnover;
				pvz_info.base_staff_payroll = location_of_pvz.base_staff_payroll;
				pvz_info.base_utilities_and_supplies = location_of_pvz.base_utilities_and_supplies;
			}
		}
	}
}


void process_food_expenses(personData& person) {
	person.costs.food = person.costs.gazuava + person.costs.meat + person.costs.vegatebles + person.costs.sweets;
	if (date.month == 12) {
		person.costs.food += calc_percent(person.costs.food, random_range(15, 20));
	}
}


void process_utilities_expenses(personData& person) {
	person.costs.utilities = person.costs.jkh + person.costs.internet;
	if ((date.month >= 1 && date.month <= 4) || (date.month >= 10 && date.month <= 12)) {
		RUB old_jkh = person.costs.jkh;
		person.costs.jkh += calc_percent(old_jkh, random_range(10, 15));
		person.costs.utilities = person.costs.jkh + person.costs.internet;
		person.costs.jkh = old_jkh;
	}
}


void apply_yearly_inflation(personData& person) {
	if (!person.stats.is_alive) return;
	if (date.month == 7) {
		person.costs.jkh = inflation(person.costs.jkh, (part_of_percent + 6) * 12);
	}
}


void add_income(personData& person, RUB amount) {
	if (!person.stats.is_alive) return;
	if (amount <= 0) return;
	person.savings += amount;
	person.stats.total_income += amount;
}


void process_salary(personData& person) {
	if (!person.stats.is_alive) return;
	RUB monthly_income = person.first_job.salary + person.second_job.salary;
	person.all_income_data += monthly_income;
	if (date.month == 12) {
		person.first_job.bonus = std::llround(person.first_job.salary * person.first_job.bonus_rate);
		monthly_income += person.first_job.bonus;
		person.all_income_data += person.first_job.bonus;
	}
	else {
		person.first_job.bonus = 0;
	}
	add_income(person, monthly_income);
}


void pay_costs(personData& person, RUB amount) {
	if (amount <= 0) return;
	person.savings -= amount;
	person.stats.total_costs += amount;
}


void process_mortage(personData& person) {
	if (!person.stats.is_alive) return;
	//if (person.name == "Anton") {
	//	if (person.now_pvz == person.max_pvz_cnt) {
	//		person.wants_mortage = true;
	//	}
	//	else {
	//		person.wants_mortage = false;
	//	}
	//}
	if (!person.wants_mortage) return;
	const double yearly_rate = 10.5;
	const double monthly_rate_percent = yearly_rate / 12.0; // ~0.875% в месяц
	if (person.has_own_flat == false) {
		RUB initial_payment = calc_percent(price_of_own_flat, 20);
		if (person.deposit >= initial_payment) {
			person.has_own_flat = true;
			person.stats.points_of_happiness += 80;
			std::string text1 = person.name + " bought a flat for " + format_money(price_of_own_flat) + "!!!";
			log_event(2, "[HOME]", text1);
			person.deposit -= initial_payment;
			person.stats.total_costs += initial_payment;
			person.mortgage = price_of_own_flat - initial_payment;
			person.costs.rent = 0;
			double r = monthly_rate_percent / 100.0;
			int months = 15 * 12;
			double factor = std::pow(1.0 + r, months);
			person.costs.for_mortage = std::llround(person.mortgage * r * factor / (factor - 1.0));
		}
	}
	else if (person.mortgage > 0) {
		RUB percent = calc_percent(person.mortgage, monthly_rate_percent);
		RUB payment = std::min(person.costs.for_mortage, person.mortgage + percent);
		pay_costs(person, payment);
		person.mortgage = person.mortgage + percent - payment;
		if (person.mortgage <= 0) {
			person.mortgage = 0;
			person.costs.for_mortage = 0;
			std::string text1 = person.name + " paid off the mortgage!!!";
			log_event(2, "[HOME]", text1);
			person.stats.points_of_happiness += 100;
		}
	}
}


void calc_safety_net(personData& person) {
	if (!person.stats.is_alive) return;
	person.safety_net = 0;
	for (auto& pvz_info : person.pvz) {
		person.safety_net += (pvz_info.base_staff_payroll + pvz_info.base_utilities_and_supplies + pvz_info.monthly_rent) * 3;
	}
	person.safety_net += (person.costs.food + person.costs.rent + person.costs.utilities + person.costs.household_expenses + person.costs.for_mortage + person.costs.transport + person.car.monthly_cost) * 3;
}

void apply_monthly_costs(personData& person) {
	if (!person.stats.is_alive) return;
	if (date.month % 3 == 0) {
		pay_costs(person, person.costs.clothes);
		person.stats.total_on_clothes += person.costs.clothes;
	}
	process_utilities_expenses(person);
	process_food_expenses(person);
	pay_costs(person, person.costs.transport);
	pay_costs(person, person.costs.food);
	pay_costs(person, person.costs.household_expenses);
	pay_costs(person, person.costs.rent);
	pay_costs(person, person.costs.utilities);
	pay_costs(person, person.costs.taxes);
	pay_costs(person, person.costs.medicine);
	pay_costs(person, person.costs.sport);
	pay_costs(person, person.costs.education);
	RUB treatment_costs = 0;
	if (person.is_sick.is_caries) {
		treatment_costs += caries.costs_to_heal_per_month;
	}
	if (person.is_sick.is_cold) {
		treatment_costs += cold.costs_to_heal_per_month;
	}
	if (person.is_sick.is_headache) {
		treatment_costs += headache.costs_to_heal_per_month;
	}
	if (person.is_sick.is_respiratory_tract_infection) {
		treatment_costs += respiratory_tract_infection.costs_to_heal_per_month;
	}
	if (person.is_sick.is_stroke) {
		treatment_costs += stroke.costs_to_heal_per_month;
	}
	pay_costs(person, treatment_costs);
	person.costs.yearly_deductible_expenses += person.costs.medicine + person.costs.sport + person.costs.education + treatment_costs;
	pay_costs(person, person.costs.unexpected_costs);
	person.costs.unexpected_costs = 0;
}


void next_month() {
	date.month++;
	if (date.month > 12) {
		date.month = 1;
		date.year++;
	}
}


RUB calc_ndfl_for_yearly_income(RUB yearly_income) {
	if (yearly_income <= 0) {
		return 0;
	}
	const RUB b1 = rubles_to_kopecks(2400000);
	const RUB b2 = rubles_to_kopecks(5000000);
	const RUB b3 = rubles_to_kopecks(20000000);
	const RUB b4 = rubles_to_kopecks(50000000);
	RUB tax = 0;
	if (yearly_income <= b1) {
		tax += yearly_income * 13 / 100;
		return tax;
	}
	tax += b1 * 13 / 100;
	if (yearly_income <= b2) {
		tax += (yearly_income - b1) * 15 / 100;
		return tax;
	}
	tax += (b2 - b1) * 15 / 100;
	if (yearly_income <= b3) {
		tax += (yearly_income - b2) * 18 / 100;
		return tax;
	}
	tax += (b3 - b2) * 18 / 100;

	if (yearly_income <= b4) {
		tax += (yearly_income - b3) * 20 / 100;
		return tax;
	}
	tax += (b4 - b3) * 20 / 100;
	tax += (yearly_income - b4) * 22 / 100;
	return tax;
}


void calculate_progressive_ndfl(personData& person) {
	if (!person.stats.is_alive) return;
	RUB monthly_taxable_income = person.first_job.salary + person.first_job.bonus + person.second_job.salary;
	if (monthly_taxable_income < 0) {
		monthly_taxable_income = 0;
	}
	RUB prev_sum = person.sum_salary_per_year;
	RUB new_sum = prev_sum + monthly_taxable_income;
	person.sum_salary_per_year = new_sum;
	RUB tax_before = calc_ndfl_for_yearly_income(prev_sum);
	RUB tax_after = calc_ndfl_for_yearly_income(new_sum);
	person.costs.taxes = std::max<RUB>(0, tax_after - tax_before);
	person.stats.total_taxes += person.costs.taxes;
	person.costs.yearly_taxes += person.costs.taxes;
}


RUB process_tax_refund(personData& person) {
	RUB deductible_base = person.costs.yearly_deductible_expenses;
	RUB max_base = rubles_to_kopecks(150000);
	if (deductible_base > max_base) {
		deductible_base = max_base;
	}
	person.refund = calc_percent(deductible_base, 13.0);
	if (person.refund > person.costs.yearly_taxes) {
		person.refund = person.costs.yearly_taxes;
	}
	person.costs.yearly_deductible_expenses = 0;
	person.costs.yearly_taxes = 0;
	return person.refund;
}


void update_yearly_info(personData& person) {
	if (!person.stats.is_alive) return;
	if (date.month == 12) {
		person.age++;
		person.sum_salary_per_year = 0;
		add_income(person, process_tax_refund(person));
		person.refund = 0;
	}
}


void index_salary(jobData& job) {
	if (date.month == 12) {
		job.salary = std::llround(job.salary * job.salary_index);
	}
}


void process_career_changes(personData& person, int raise, int decrease) {
	if (!person.stats.is_alive) return;
	if (person.has_first_job)
	{
		if (date.month == 7) {
			if (check_chance(raise)) {
				person.first_job.salary += std::llround(person.first_job.salary * random_range(7, 13) / 100.0);
				person.stats.cnt_raises++;
				std::string text1 = person.name + " got promoted!";
				log_event(2, "[JOB]", text1);
				person.stats.points_of_happiness += 20;
			}
			else if (check_chance(decrease)) {
				person.first_job.salary -= std::llround(person.first_job.salary * random_range(6, 10) / 100.0);
				person.stats.cnt_decrease++;
				std::string text1 = person.name + " got demoted :(";
				log_event(2, "[JOB]", text1);
				person.stats.points_of_happiness -= 25;
			}
		}
	}
}


void try_adopt_pet(personData& person) {
	if (person.pet.is_alive == false && check_chance(random_range(30.0 / 12.0, 50.0 / 12.0))) {
		person.pet = create_pet();
		person.pet.is_alive = true;
		RUB costs = std::lround(random_range(rubles_to_kopecks(8000), rubles_to_kopecks(20000)));
		person.stats.total_on_pet += costs;
		pay_costs(person, costs);
		person.stats.points_of_happiness += std::lround(random_range(35, 60));
		std::string text1 = person.name + " has new pet. Its name is " + person.pet.name;
		log_event(2, "[PET]", text1);
	}
}


void process_pet_expenses(personData& person) {
	if (person.pet.is_alive) {
		pay_costs(person, person.pet.costs);
		person.stats.total_on_pet += person.pet.costs;
		person.stats.points_of_happiness += std::lround(random_range(2, 4));
		if (check_chance(person.pet.rate_of_diseases * person.pet.months / 12)) {
			std::string text1 = person.name + " had a visit to the vet";
			log_event(3, "[VET]", text1);
			pay_costs(person, person.pet.costs + calc_percent(person.pet.costs, 30));
			person.stats.total_on_pet += person.pet.costs + calc_percent(person.pet.costs, 30);
		}
	}
}


void update_pet_age(personData& person) {
	if (person.pet.is_alive) {
		person.pet.months++;
		if (person.pet.month_to_live == person.pet.months) {
			person.pet.is_alive = false;
			person.pet.costs = 0;
			person.stats.points_of_happiness += std::lround(random_range(-80, -50));
			std::string text1 = person.name + "'s pet " + person.pet.name + " is dead. RIP";
			log_event(2, "[PET]", text1);
		}
	}
}


void persons_pet(personData& person) {
	if (!person.stats.is_alive) return;
	try_adopt_pet(person);
	process_pet_expenses(person);
	update_pet_age(person);
}


void try_buy_car(personData& person) {
	if (person.costs.transport == 0) {
		return;
	}
	if (!check_chance(person.wants_to_buy_car)) {
		return;
	}

	carData target = sedan;
	if (date.month == 1 || date.month == 5 || date.month == 9) {
		target = hatchback;
	}
	else if (date.month == 2 || date.month == 6 || date.month == 10) {
		target = coupe;
	}
	else if (date.month == 3 || date.month == 7 || date.month == 11) {
		target = crossover;
	}

	RUB required_deposit = std::llround(target.cost * 1.5);
	if (person.deposit >= required_deposit) {
		person.deposit -= target.cost;
		person.car = target;
		person.costs.transport = 0;
		std::string text1 = person.name + " bought new car: " + person.car.name + " for " + format_money(target.cost);
		log_event(2, "[CAR]", text1);
		person.stats.total_costs += target.cost;
		person.stats.points_of_happiness += 35;
		person.stats.total_on_car += target.cost;
	}
}


void process_car_monthly_costs(personData& person) {
	if (person.costs.transport == 0) {
		person.stats.points_of_happiness += 2;
		pay_costs(person, person.car.monthly_cost);
		person.stats.total_on_car += person.car.monthly_cost;
	}
}


void process_car_calendar_costs(personData& person) {
	if (person.costs.transport == 0) {
		if (date.month == 10 || date.month == 4) {
			pay_costs(person, person.car.calendar_costs);
			person.stats.total_on_car += person.car.calendar_costs;
		}
	}
}


void process_car_events(personData& person) {
	if (person.costs.transport == 0) {
		if (check_chance(accident.chance_to_happen)) {
			if (check_chance(accident.chance_to_dead)) {
				std::string text1 = person.name + " died in the car accident";
				log_event(2, "[LIFE]", text1);
				person.stats.is_alive = false;
				person.stats.status = "Dead";
				return;
			}
			else {
				std::string text1 = person.name + " had a serious car accident";
				log_event(2, "[CAR]", text1);
				pay_costs(person, accident.cost_of_event);
				person.costs.transport = base_transport_cost;
				person.stats.total_on_car += accident.cost_of_event;
				person.car = no_car;
				person.stats.points_of_happiness += accident.lose_points_of_happiness;
				return;
			}
		}
		if (check_chance(punctured_tire.chance_to_happen)) {
			std::string text1 = person.name + "'s car had a " + punctured_tire.name;
			log_event(3, "[CAR]", text1);
			pay_costs(person, punctured_tire.cost_of_event);
			person.stats.total_on_car += punctured_tire.cost_of_event;
			person.stats.points_of_happiness += punctured_tire.lose_points_of_happiness;
		}
		if (check_chance(breaking.chance_to_happen)) {
			std::string text1 = person.name + "'s car had a " + breaking.name;
			log_event(3, "[CAR]", text1);
			pay_costs(person, breaking.cost_of_event);
			person.stats.total_on_car += breaking.cost_of_event;
			person.stats.points_of_happiness += breaking.lose_points_of_happiness;
		}
	}
}


void update_car_state(personData& person) {
	if (person.costs.transport != 0) {
		return;
	}
	person.car.month_old++;
	person.car.cost -= std::llround(person.car.cost * 0.007);

	if (person.car.month_old >= 8 * 12) {
		person.deposit += person.car.cost;
		log_event(2, "[CAR]", person.name + " sold " + person.car.name + " for " + format_money(person.car.cost));
		person.car = no_car;
		person.costs.transport = base_transport_cost;
	}
}


void process_car(personData& person) {
	if (!person.stats.is_alive) return;
	try_buy_car(person);
	process_car_events(person);
	if (!person.stats.is_alive) {
		return;
	}
	process_car_calendar_costs(person);
	process_car_monthly_costs(person);
	update_car_state(person);
}


void try_open_pvz(personData& person) {
	if (person.max_pvz_cnt > person.now_pvz) {
		int idx_brand = std::lround(random_range(0, pvz_brands.size() - 1));
		pvzBrandData chosen_brand = pvz_brands[idx_brand];
		int idx_location = std::lround(random_range(0, pvz_locations.size() - 1));
		pvzLocationData chosen_location = pvz_locations[idx_location];
		if (person.deposit >= (chosen_brand.startup_cost + chosen_location.monthly_rent + chosen_location.base_staff_payroll + chosen_location.base_utilities_and_supplies) * 2) {
			person.now_pvz++;
			pvzData pvz;
			pvz.brand_name = chosen_brand.name;
			pvz.commission_rate = chosen_brand.commission_rate;
			pvz.recognition_factor = chosen_brand.recognition_factor;
			pvz.fine_multiplier = chosen_brand.fine_multiplier;
			pvz.startup_support_per_month = chosen_brand.startup_support_per_month;
			pvz.support_months = chosen_brand.support_months;
			pvz.location_name = chosen_location.name;
			pvz.monthly_rent = chosen_location.monthly_rent;
			pvz.max_monthly_turnover = chosen_location.max_monthly_turnover;
			pvz.base_staff_payroll = chosen_location.base_staff_payroll;
			pvz.base_utilities_and_supplies = chosen_location.base_utilities_and_supplies;
			pvz.ramp_up_months = chosen_location.ramp_up_months;
			pvz.competitor_chance = chosen_location.competitor_chance;
			pvz.fine = chosen_brand.fine;
			person.pvz.push_back(pvz);
			person.deposit -= chosen_brand.startup_cost;
			person.stats.total_costs += chosen_brand.startup_cost;
			person.stats.points_of_happiness += 10;
			std::string text2 = person.name + " opened PVZ of " + pvz.brand_name + " in " + pvz.location_name;
			log_event(2, "[PVZ]", text2);
			person.pvz[person.pvz.size() - 1].total_costs += chosen_brand.startup_cost;
			person.pvz[person.pvz.size() - 1].costs_data_per_month += chosen_brand.startup_cost;
		}
	}
}


void calc_pvz_revenue(personData& person) {
	for (auto& pvz_info : person.pvz) {
		RUB pvz_income = 0;
		if (pvz_info.month_of_pvz > pvz_info.ramp_up_months) {
			if (date.crisis) {
				pvz_info.income_now = std::llround(pvz_info.max_monthly_turnover * pvz_info.recognition_factor * pvz_info.commission_rate / 100 * 0.8);
			}
			else {
				pvz_info.income_now = std::llround(pvz_info.max_monthly_turnover * pvz_info.recognition_factor * pvz_info.commission_rate / 100);
			}
		}
		else {
			pvz_info.total_income += pvz_income;
			pvz_info.income_data_per_month += pvz_income;
			RUB first_income = 1 + std::llround(pvz_info.max_monthly_turnover / pvz_info.ramp_up_months);
			double factor = pow(pvz_info.max_monthly_turnover / (double)first_income, 1.0 / pvz_info.ramp_up_months);
			if (date.crisis) {
				pvz_info.income_now = std::llround(first_income * pow(factor, pvz_info.month_of_pvz) * pvz_info.recognition_factor * pvz_info.commission_rate / 100 * 0.8);
			}
			else {
				pvz_info.income_now = std::llround(first_income * pow(factor, pvz_info.month_of_pvz) * pvz_info.recognition_factor * pvz_info.commission_rate / 100);
			}
			if (pvz_info.income_now > std::llround(pvz_info.max_monthly_turnover * pvz_info.recognition_factor * pvz_info.commission_rate / 100)) {
				if (date.crisis) {
					pvz_info.income_now = std::llround(pvz_info.max_monthly_turnover * pvz_info.recognition_factor * pvz_info.commission_rate / 100 * 0.8);
				}
				else {
					pvz_info.income_now = std::llround(pvz_info.max_monthly_turnover * pvz_info.recognition_factor * pvz_info.commission_rate / 100);
				}
			}
			pvz_info.income_now += pvz_info.startup_support_per_month;
		}
		pvz_income += pvz_info.income_now;
		pvz_info.total_income += pvz_income;
		pvz_info.income_data_per_month += pvz_income;
		add_income(person, pvz_income);
	}
}


void process_pvz_expenses(personData& person) {
	for (auto& pvz_info : person.pvz) {
		pay_costs(person, pvz_info.base_utilities_and_supplies);
		pay_costs(person, pvz_info.base_staff_payroll);
		pay_costs(person, pvz_info.monthly_rent);
		pvz_info.total_costs += pvz_info.base_utilities_and_supplies + pvz_info.base_staff_payroll + pvz_info.monthly_rent;
		pvz_info.costs_data_per_month += pvz_info.base_utilities_and_supplies + pvz_info.base_staff_payroll + pvz_info.monthly_rent;
	}
}


void process_pvz_events(personData& person) {
	for (auto& pvz_info : person.pvz) {
		if (check_chance(1)) { //кадровые проблемы
			std::string text1 = person.name + " has staffing issues with " + pvz_info.brand_name + " in " + pvz_info.location_name;
			log_event(3, "[PVZ]", text1);
			pay_costs(person, std::llround(pvz_info.base_staff_payroll / 4 * pvz_info.fine_multiplier));
			person.stats.points_of_happiness += -1;
			pvz_info.total_costs += std::llround(pvz_info.base_staff_payroll / 4 * pvz_info.fine_multiplier);
			pvz_info.costs_data_per_month += std::llround(pvz_info.base_staff_payroll / 4 * pvz_info.fine_multiplier);
		}
		if (check_chance(3)) { //проверки маркетплейса и штрафы
			std::string text1 = person.name + " has marketplace audits and fines with " + pvz_info.brand_name + " in " + pvz_info.location_name;
			log_event(3, "[PVZ]", text1);
			pay_costs(person, std::llround(pvz_info.base_staff_payroll / 2 * pvz_info.fine_multiplier));
			person.stats.points_of_happiness += -3;
			pvz_info.total_costs += std::llround(pvz_info.base_staff_payroll / 2 * pvz_info.fine_multiplier);
			pvz_info.costs_data_per_month += std::llround(pvz_info.base_staff_payroll / 2 * pvz_info.fine_multiplier);
		}
		if (check_chance(pvz_info.competitor_chance / 5.0)) { //открытие нового пвз рядом (конкурент)
			std::string text1 = person.name + " has problems caused by a competitor with " + pvz_info.brand_name + " in " + pvz_info.location_name;
			log_event(3, "[PVZ]", text1);
			pvz_info.income_now = std::llround(pvz_info.income_now * 3 / 5);
			person.stats.points_of_happiness += -5;
		}
		if (check_chance(10.0 / 5.0)) { //поломки оборудования
			std::string text1 = person.name + " has equipment breakdowns with " + pvz_info.brand_name + " in " + pvz_info.location_name;
			log_event(3, "[PVZ]", text1);
			pay_costs(person, std::llround(pvz_info.base_utilities_and_supplies));
			person.stats.points_of_happiness += -2;
			pvz_info.total_costs += pvz_info.base_utilities_and_supplies;
			pvz_info.costs_data_per_month += pvz_info.base_utilities_and_supplies;
		}
		if (check_chance(5.0 / 5.0)) { //необоснованные поток большого числа клиентов
			std::string text1 = person.name + " has a large flow of clients with " + pvz_info.brand_name + " in " + pvz_info.location_name;
			log_event(3, "[PVZ]", text1);
			person.stats.points_of_happiness += 5;
			add_income(person, std::llround(pvz_info.income_now * 0.3));
			pvz_info.income_now += pvz_info.income_now * 0.3;
			person.all_income_data += std::llround(pvz_info.income_now * 0.3);
			pvz_info.total_income += std::llround(pvz_info.income_now * 0.3);
			pvz_info.income_data_per_month += std::llround(pvz_info.income_now * 0.3);
		}
	}
}


void process_pvz_ratings(personData& person) {
	for (auto& pvz_info : person.pvz) {
		pvz_info.cnt_ratings = 1 + std::round(pvz_info.income_now / average_transaction_value * 0.14); // считаем примерное кол-во отзывов, и берем в учет, что средняя цена покупки была равна 1500р и что отзывы оставляют 14 процентов людей
		double promez_rate = 0.0;
		for (int cnt = 1; cnt <= std::round(pvz_info.cnt_ratings / 5 * 2); cnt++) {
			promez_rate += random_range(3.5, 5.0);
		}
		for (int cnt = 1; cnt <= std::round(pvz_info.cnt_ratings / 5 * 2); cnt++) {
			promez_rate += random_range(2.5, 3.5);
		}
		for (int cnt = 1; cnt <= std::round(pvz_info.cnt_ratings / 5); cnt++) {
			promez_rate += random_range(0.0, 2.5);
		}
		pvz_info.rate = promez_rate / pvz_info.cnt_ratings;

		if (pvz_info.rate >= 3 && pvz_info.rate < 3.5) {
			pay_costs(person, std::llround(pvz_info.fine * pvz_info.fine_multiplier / 2));
			pvz_info.total_costs += std::llround(pvz_info.fine * pvz_info.fine_multiplier / 2);
			pvz_info.costs_data_per_month += std::llround(pvz_info.fine * pvz_info.fine_multiplier / 2);
		}
		else if (pvz_info.rate >= 2.5 && pvz_info.rate < 3) {
			pay_costs(person, std::llround(pvz_info.fine * pvz_info.fine_multiplier));
			pvz_info.total_costs += std::llround(pvz_info.fine * pvz_info.fine_multiplier);
			pvz_info.costs_data_per_month += std::llround(pvz_info.fine * pvz_info.fine_multiplier);
		}
		else if (pvz_info.rate < 2.5) {
			pay_costs(person, std::llround(pvz_info.fine * pvz_info.fine_multiplier * 2));
			pvz_info.total_costs += std::llround(pvz_info.fine * pvz_info.fine_multiplier * 2);
			pvz_info.costs_data_per_month += std::llround(pvz_info.fine * pvz_info.fine_multiplier * 2);
		}
	}
}


void process_pvz_taxes(personData& person) {
	for (auto& pvz_info : person.pvz) {
		person.costs.taxes += std::llround(pvz_info.income_now * 6 / 100); // берется налог в 6 процентов со всего дохода
		person.costs.taxes += std::llround(pvz_info.base_staff_payroll * 15 / 100); // взносы за сотрудников
		person.stats.total_taxes += std::llround(pvz_info.income_now * 6 / 100) + std::llround(pvz_info.base_staff_payroll * 15 / 100);
		pvz_info.total_costs += std::llround(pvz_info.income_now * 6 / 100) + std::llround(pvz_info.base_staff_payroll * 15 / 100);
		pvz_info.costs_data_per_month += std::llround(pvz_info.income_now * 6 / 100) + std::llround(pvz_info.base_staff_payroll * 15 / 100);
	}
}


void evaluate_pvz_status(personData& person) {
	if (person.now_pvz == 0) return;
	for (int i = person.pvz.size() - 1; i >= 0; i--) {
		person.pvz[i].month_of_pvz++;
		if (person.pvz[i].costs_data_per_month > person.pvz[i].income_data_per_month) {
			person.pvz[i].cnt_of_minuses++;
		}
		else if(person.pvz[i].cnt_of_minuses > 0) {
			person.pvz[i].cnt_of_minuses = 0;
			person.stats.points_of_happiness += 10;
			std::string text1 = person.name + "'s PVZ " + person.pvz[i].brand_name + " in " + person.pvz[i].location_name + " started generating profit";
			log_event(2, "[PVZ]", text1);
		}

		if (person.pvz[i].month_of_pvz > person.pvz[i].support_months && person.pvz[i].cnt_of_minuses == 9) {
			std::string text2 = person.name + " closed PVZ " + person.pvz[i].brand_name + " in " + person.pvz[i].location_name + " due to a lack of profit";
			log_event(2, "[PVZ]", text2);
			person.stats.points_of_happiness += -10;
			person.pvz.erase(person.pvz.begin() + i);
			person.now_pvz--;
			continue;
		}

		if (person.pvz[i].rate < 2.0) {
			std::string text2 = person.name + " closed PVZ " + person.pvz[i].brand_name + " in " + person.pvz[i].location_name + " due to a poor rating";
			log_event(2, "[PVZ]", text2);
			person.stats.points_of_happiness += -10;
			person.pvz.erase(person.pvz.begin() + i);
			person.now_pvz--;
			continue;
		}

		person.pvz[i].costs_data_per_month = 0;
		person.pvz[i].income_data_per_month = 0;
	}
}


void process_pvz_network(personData& person) {
	if (!person.stats.is_alive) return;
	try_open_pvz(person);
	calc_pvz_revenue(person);
	process_pvz_events(person);
	process_pvz_expenses(person);
	process_pvz_ratings(person);
	process_pvz_taxes(person);
	evaluate_pvz_status(person);
}


personData create_vera() {
	personData person;
	person.name = "Vera";
	person.age = 22;
	person.has_first_job = true;
	person.first_job = manager;
	person.has_second_job = true;
	person.second_job = tutor;
	person.savings = rubles_to_kopecks(30000);
	person.stats.min_savings = person.savings;
	person.costs.meat = rubles_to_kopecks(6000);
	person.costs.vegatebles = rubles_to_kopecks(4000);
	person.costs.sweets = rubles_to_kopecks(3000);
	person.costs.gazuava = rubles_to_kopecks(3000);
	person.costs.household_expenses = rubles_to_kopecks(3500);
	person.costs.jkh = rubles_to_kopecks(3000);
	person.costs.internet = rubles_to_kopecks(1000);
	person.costs.rent = rubles_to_kopecks(25000);
	person.chance_to_raise = 15;
	person.chance_to_decrease = 8;
	person.costs.education = rubles_to_kopecks(3000);
	person.costs.medicine = rubles_to_kopecks(2000);
	person.costs.sport = rubles_to_kopecks(3000);
	person.costs.clothes = rubles_to_kopecks(10000);
	person.wants_mortage = true;
	person.wants_to_buy_car = 15;
	person.max_pvz_cnt = 1;
	return person;
}


personData create_anton() {
	personData person;
	person.name = "Anton";
	person.age = 26;
	person.has_first_job = true;
	person.first_job = reporter;
	person.has_second_job = false;
	person.second_job = none;
	person.savings = rubles_to_kopecks(80000);
	person.stats.min_savings = person.savings;
	person.costs.meat = rubles_to_kopecks(8000);
	person.costs.vegatebles = rubles_to_kopecks(6000);
	person.costs.sweets = rubles_to_kopecks(2000);
	person.costs.gazuava = rubles_to_kopecks(4000);
	person.costs.household_expenses = rubles_to_kopecks(4000);
	person.costs.jkh = rubles_to_kopecks(3200);
	person.costs.internet = rubles_to_kopecks(1500);
	person.costs.rent = rubles_to_kopecks(30000);
	person.chance_to_raise = 15;
	person.chance_to_decrease = 7;
	person.costs.education = rubles_to_kopecks(0);
	person.costs.medicine = rubles_to_kopecks(2000);
	person.costs.sport = rubles_to_kopecks(4000);
	person.costs.clothes = rubles_to_kopecks(12000);
	person.wants_mortage = false;
	person.wants_to_buy_car = 40;
	person.max_pvz_cnt = 5;
	return person;
}


void update_debt_status(personData& person) {
	if (!person.stats.is_alive) return;
	if (person.savings < 0) {
		pay_costs(person, calc_percent(-person.savings, 20.0 / 12.0));
		person.stats.month_in_debt++;
		person.stats.points_of_happiness -= 15;
		person.stats.has_been_in_debt = true;
	}
	if (person.stats.min_savings > person.savings) {
		person.stats.min_savings = person.savings;
	}
}


void process_deposit(personData& person) {
	if (!person.stats.is_alive) return;
	if (person.savings > person.safety_net) {
		person.deposit += person.savings - person.safety_net;
		person.savings -= person.savings - person.safety_net;
	}
	else if (person.savings < person.safety_net && person.deposit > 0) {
		RUB need = person.safety_net - person.savings;
		RUB withdraw = std::min(need, person.deposit);
		person.deposit -= withdraw;
		person.savings += withdraw;
	}
	if (person.deposit > 0) {
		double yearly_rate = random_range(part_of_percent + 3.0, part_of_percent + 6.0);
		RUB percent = calc_percent(person.deposit, yearly_rate / 12.0);
		person.deposit += percent;
		person.stats.total_income += percent;
	}
}


RUB calc_net_worth(personData& person) {
	RUB flat_value = 0;
	if (person.has_own_flat) {
		flat_value = price_of_own_flat;
	}
	else {
		flat_value = 0;
	}
	person.own_flat_value = flat_value;
	person.net_worth = person.savings + person.deposit + flat_value + person.car.cost - person.mortgage;
	return person.net_worth;
}


void process_job_events(personData& person) {
	if (!person.stats.is_alive) return;
	if (!person.has_second_job) {
		if (check_chance(10.0)) { // шанс найти, если нет подработки
			person.has_second_job = true;
			if (person.name == "Vera") {
				person.second_job = tutor;
				std::string text1 = person.name + " found second job: Tutor";
				log_event(2, "[JOB]", text1);
				person.stats.points_of_happiness += 30;
			}
			else {
				person.second_job = freelancer;
				std::string text1 = person.name + " found second job: Freelancer";
				log_event(2, "[JOB]", text1);
				person.stats.points_of_happiness += 30;
			}
		}
	}
	else if (check_chance(12.0 / 12.0)) { // шанс потерять, если подработка есть
		person.stats.cnt_of_losing_second_job++;
		person.has_second_job = false;
		person.stats.points_of_happiness -= 20;
		person.second_job = none;
		std::string text1 = person.name + " lost second job :(";
		log_event(2, "[JOB]", text1);
	}

	if (!person.has_first_job) {
		if (check_chance(40.0)) { // шанс найти, если нет основной работы
			person.has_first_job = true;
			if (person.name == "Vera") {
				person.first_job = manager;
				std::string text1 = person.name + " found first job: Manager";
				log_event(2, "[JOB]", text1);
				person.stats.points_of_happiness += 50;
			}
			else {
				person.first_job = reporter;
				std::string text1 = person.name + " found first job: Reporter";
				log_event(2, "[JOB]", text1);
				person.stats.points_of_happiness += 50;
			}
		}
	}
	else if (check_chance(8.0 / 12.0)) { // шанс потерять, если основная работа есть
		person.stats.cnt_of_losing_first_job++;
		person.has_first_job = false;
		person.stats.points_of_happiness -= 40;
		person.first_job = none;
		std::string text1 = person.name + " lost first job :(";
		log_event(2, "[JOB]", text1);
	}
}


void simulate_month(personData& person) {
	change_chances_of_diseases();
	change_chance_of_unexpected_costs();
	check_health(person);
	process_unexpected_costs(person);
	process_career_changes(person, person.chance_to_raise, person.chance_to_decrease);
	process_job_events(person);
	process_salary(person);
	calculate_progressive_ndfl(person);
	process_pvz_network(person);
	process_car(person);
	apply_monthly_costs(person);
	persons_pet(person);
	update_yearly_info(person);
	apply_monthly_inflation(person);
	apply_yearly_inflation(person);
	process_mortage(person);
	calc_safety_net(person);
	process_deposit(person);
	update_debt_status(person);
	index_salary(person.first_job);
	index_salary(person.second_job);
}


void end_of_the_year(personData& person) {
	std::string text = "Unemployed";
	if (person.has_first_job && person.has_second_job) {
		text = person.first_job.name + " + " + person.second_job.name;
	}
	if (person.has_first_job && !person.has_second_job) {
		text = person.first_job.name;
	}
	if (!person.has_first_job && person.has_second_job) {
		text = person.second_job.name;
	}
	if (calc_net_worth(person) >= 0) {
		std::cout << GRAY << "| " << RESET << std::setw(6) << person.name << "(" << person.age << ")" << GRAY << " | " << RESET
			<< "Net Worth: " << GREEN << std::setw(20) << format_money(calc_net_worth(person)) << RESET << GRAY << " | " << RESET << std::left << std::setw(32) << text << std::endl;
	}
	else {
		std::cout << GRAY << "| " << RESET << std::setw(6) << person.name << "(" << person.age << ")" << GRAY << " | " << RESET
			<< "Net Worth: " << RED << std::setw(20) << format_money(calc_net_worth(person)) << RESET << GRAY << " | " << RESET << std::left << std::setw(32) << text << std::endl;
	}
}


void print_yearly_checkpoint(personData& person_1, personData& person_2) {
	if (date.month == 12) {
		if (log_mode >= 2) {
			std::cout << std::left << GRAY << std::setw(9) << "Year End" << RESET;
			end_of_the_year(person_1);
			std::cout << std::left << std::setw(9) << " ";
			end_of_the_year(person_2);
			std::cout << std::endl;
		}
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


std::string format_money_diff(const personData& person_1, const personData& person_2, RUB v1, RUB v2) {
	if (v1 == v2) {
		return GRAY + "Tie" + RESET;
	}
	else if (v1 > v2) {
		if (v2 <= 0) {
			return CYAN + person_1.name + RESET + " (" + format_money(v1 - v2) + ")";
		}
		else {
			long long diff_percent = std::llround(static_cast<double>(v1 - v2) / v2 * 100);
			return CYAN + person_1.name + RESET + " (" + format_money(v1 - v2) + ", +" + std::to_string(diff_percent) + "%)";
		}
	}
	else {
		if (v1 <= 0) {
			return MAGENTA + person_2.name + RESET + " (" + format_money(v2 - v1) + ")";
		}
		else {
			long long diff_percent = std::llround(static_cast<double>(v2 - v1) / v1 * 100);
			return MAGENTA + person_2.name + RESET + " (" + format_money(v2 - v1) + ", +" + std::to_string(diff_percent) + "%)";
		}
	}
}


std::string format_int_diff(const personData& person_1, const personData& person_2, RUB v1, RUB v2) {
	if (v1 == v2) {
		return GRAY + "Tie" + RESET;
	}
	else if (v1 > v2) {
		if (v2 <= 0) {
			return CYAN + person_1.name + RESET + " (" + std::to_string(v1 - v2) + ")";
		}
		else {
			long long diff_percent = std::llround(static_cast<double>(v1 - v2) / v2 * 100);
			return CYAN + person_1.name + RESET + " (" + std::to_string(v1 - v2) + ", +" + std::to_string(diff_percent) + "%)";
		}
	}
	else {
		if (v1 <= 0) {
			return MAGENTA + person_2.name + RESET + " (" + std::to_string(v2 - v1) + ")";
		}
		else {
			long long diff_percent = std::llround(static_cast<double>(v2 - v1) / v1 * 100);
			return MAGENTA + person_2.name + RESET + " (" + std::to_string(v2 - v1) + ", +" + std::to_string(diff_percent) + "%)";
		}
	}
}


std::string format_one_fraction_two(const personData& person, int v1, int v2) {
	return std::to_string(v1) + " / " + std::to_string(v2);
}


void print_final_table(personData& person_1, personData& person_2) {
	print_table_divider();
	if(log_mode == -1) {
		std::cout << "|" << std::left << BOLD << CYAN << std::setw(24) << " METRIC" << RESET << "| " << std::setw(23) << person_1.name << "| " << std::setw(23) << person_2.name << "|" << BOLD << CYAN << std::setw(40) << " DIFFERENCE" << RESET << "|" << std::endl;
	}
	else{
		std::string status1 = GREEN;
		std::string status2 = GREEN;
		if (!person_1.stats.is_alive) {
			status1 = RED;
		}
		if (!person_2.stats.is_alive) {
			status2 = RED;
		}
		std::string str1 = " " + person_1.name + ": " + status1 + person_1.stats.status + RESET + ", age " + std::to_string(person_1.age);
		std::string str2 = " " + person_2.name + ": " + status2 + person_2.stats.status + RESET + ", age " + std::to_string(person_2.age);
		std::cout << "|" << std::left << BOLD << CYAN << std::setw(24) << " METRIC" << RESET << "|" << std::setw(33) << str1 << "|" << std::setw(33) << str2 << "|" << BOLD << CYAN << std::setw(40) << " DIFFERENCE" << RESET << "|" << std::endl;
	}
	print_table_divider();
	print_table_section("ASSETS");
	print_table_row("Net Worth", format_money(person_1.net_worth), format_money(person_2.net_worth), format_money_diff(person_1, person_2, person_1.net_worth, person_2.net_worth));
	print_table_row("Card Balance", format_money(person_1.savings), format_money(person_2.savings), format_money_diff(person_1, person_2, person_1.savings, person_2.savings));
	print_table_row("Deposit", format_money(person_1.deposit), format_money(person_2.deposit), format_money_diff(person_1, person_2, person_1.deposit, person_2.deposit));
	print_table_row("Amount of PVZ", std::to_string(person_1.now_pvz), std::to_string(person_2.now_pvz), format_int_diff(person_1, person_2, person_1.now_pvz, person_2.now_pvz));
	print_table_row("Own Car Value", format_money(person_1.car.cost), format_money(person_2.car.cost), format_money_diff(person_1, person_2, person_1.car.cost, person_2.car.cost));
	print_table_row("Own Flat Value", format_money(person_1.own_flat_value), format_money(person_2.own_flat_value), format_money_diff(person_1, person_2, person_1.own_flat_value, person_2.own_flat_value));
	print_table_row("Remaining Mortgage", format_money(person_1.mortgage), format_money(person_2.mortgage), format_money_diff(person_1, person_2, person_1.mortgage, person_2.mortgage));
	print_table_row("Min Balance", format_money(person_1.stats.min_savings), format_money(person_2.stats.min_savings), format_money_diff(person_1, person_2, person_1.stats.min_savings, person_2.stats.min_savings));
	print_table_divider();
	print_table_section("CASH FLOW");
	print_table_row("Total Income", format_money(person_1.stats.total_income), format_money(person_2.stats.total_income), format_money_diff(person_1, person_2, person_1.stats.total_income, person_2.stats.total_income));
	print_table_row("Total Expenses", format_money(person_1.stats.total_costs), format_money(person_2.stats.total_costs), format_money_diff(person_1, person_2, person_1.stats.total_costs, person_2.stats.total_costs));
	print_table_row("Taxes Paid", format_money(person_1.stats.total_taxes), format_money(person_2.stats.total_taxes), format_money_diff(person_1, person_2, person_1.stats.total_taxes, person_2.stats.total_taxes));
	print_table_row("Spent on Car", format_money(person_1.stats.total_on_car), format_money(person_2.stats.total_on_car), format_money_diff(person_1, person_2, person_1.stats.total_on_car, person_2.stats.total_on_car));
	print_table_row("Spent on Clothes", format_money(person_1.stats.total_on_clothes), format_money(person_2.stats.total_on_clothes), format_money_diff(person_1, person_2, person_1.stats.total_on_clothes, person_2.stats.total_on_clothes));
	print_table_row("Spent on Pets", format_money(person_1.stats.total_on_pet), format_money(person_2.stats.total_on_pet), format_money_diff(person_1, person_2, person_1.stats.total_on_pet, person_2.stats.total_on_pet));
	print_table_divider();
	print_table_section("LIFE STATS");
	print_table_row("Happiness", std::to_string(person_1.stats.points_of_happiness), std::to_string(person_2.stats.points_of_happiness), format_int_diff(person_1, person_2, person_1.stats.points_of_happiness, person_2.stats.points_of_happiness));
	print_table_row("Raises / Demotions", format_one_fraction_two(person_1, person_1.stats.cnt_raises, person_1.stats.cnt_decrease), format_one_fraction_two(person_2, person_2.stats.cnt_raises, person_2.stats.cnt_decrease), GRAY + "-" + RESET);
	print_table_row("Job Losses (1st / 2nd)", format_one_fraction_two(person_1, person_1.stats.cnt_of_losing_first_job, person_1.stats.cnt_of_losing_second_job), format_one_fraction_two(person_2, person_2.stats.cnt_of_losing_first_job, person_2.stats.cnt_of_losing_second_job), GRAY + "-" + RESET);
	print_table_row("Illnesses", std::to_string(std::round(person_1.stats.cnt_disease)), std::to_string(std::round(person_2.stats.cnt_disease)), format_int_diff(person_1, person_2, person_1.stats.cnt_disease, person_2.stats.cnt_disease));
	print_table_row("Months in Debt", std::to_string(person_1.stats.month_in_debt), std::to_string(person_2.stats.month_in_debt), format_int_diff(person_1, person_2, person_1.stats.month_in_debt, person_2.stats.month_in_debt));
	print_table_divider();
}


void steal_data(personData& person, personData& average) {
	average.net_worth += person.net_worth;
	average.savings += person.savings;
	average.deposit += person.deposit;
	average.now_pvz += person.now_pvz;
	average.car.cost += person.car.cost;
	if (person.own_flat_value != 0) {
		average.cnt_of_flats++;
	}
	if (average.cnt_of_flats != 0) {
		average.own_flat_value += person.own_flat_value;
	}
	average.mortgage += person.mortgage;
	average.stats.min_savings += person.stats.min_savings;
	average.stats.total_income += person.stats.total_income;
	average.stats.total_costs += person.stats.total_costs;
	average.stats.total_taxes += person.stats.total_taxes;
	average.stats.total_on_car += person.stats.total_on_car;
	average.stats.total_on_clothes += person.stats.total_on_clothes;
	average.stats.total_on_pet += person.stats.total_on_pet;
	average.stats.points_of_happiness += person.stats.points_of_happiness;
	average.stats.cnt_raises += person.stats.cnt_raises;
	average.stats.cnt_decrease += person.stats.cnt_decrease;
	average.stats.cnt_of_losing_first_job += person.stats.cnt_of_losing_first_job;
	average.stats.cnt_of_losing_second_job += person.stats.cnt_of_losing_second_job;
	average.stats.cnt_disease += person.stats.cnt_disease;
	average.stats.month_in_debt += person.stats.month_in_debt;
}


void normalize(personData& average, int number) {
	average.net_worth /= number;
	average.savings /= number;
	average.deposit /= number;
	average.now_pvz /= number;
	average.car.cost /= number;
	if (average.cnt_of_flats != 0) {
		average.own_flat_value /= average.cnt_of_flats;
	}	
	average.mortgage /= number;
	average.stats.min_savings /= number;
	average.stats.total_income /= number;
	average.stats.total_costs /= number;
	average.stats.total_taxes /= number;
	average.stats.total_on_car /= number;
	average.stats.total_on_clothes /= number;
	average.stats.total_on_pet /= number;
	average.stats.points_of_happiness /= number;
	average.stats.cnt_raises /= number;
	average.stats.cnt_decrease /= number;
	average.stats.cnt_of_losing_first_job /= number;
	average.stats.cnt_of_losing_second_job /= number;
	average.stats.cnt_disease /= number;
	average.stats.month_in_debt /= number;
}


void reset_globals() {
	date = simDate{};
	base_transport_cost = rubles_to_kopecks(3500);
	pvz_brands = { create_ozon_brand(), create_wb_brand(), create_yandex_brand() };
	pvz_locations = { create_sleeping_district(), create_high_traffic_street(), create_new_residential_complex() };
	average_transaction_value = rubles_to_kopecks(1500);
	price_of_own_flat = rubles_to_kopecks(5500000);
	hatchback = create_hatchback();
	crossover = create_crossover();
	coupe = create_coupe();
	sedan = create_sedan();
	manager = create_manager();
	reporter = create_reporter();
	tutor = create_tutor();
	freelancer = create_freelancer();
	breaking = create_breaking();
	punctured_tire = create_punctured_tire();
	accident = create_accident();
	broken_phone = create_broken_phone();
	broken_household_appliances = create_broken_household_appliances();
	friends_invited_to_event = create_friends_invited_to_event();
	caries = create_caries();
	cold = create_cold();
	stroke = create_stroke();
	respiratory_tract_infection = create_respiratory_tract_infection();
	headache = create_headache();
	part_of_percent = 4;
}


void A_B_test() {
	personData average_vera = create_average_vera();
	personData average_anton = create_average_anton();
	for (int numbers = 0; numbers < numbers_of_simulations; numbers++) {
		reset_globals();
		personData vera = create_vera();
		personData anton = create_anton();
		int total_months = 25 * 12;
		for (int step = 0; step < total_months; step++) {
			simulate_month(vera);
			simulate_month(anton);
			apply_global_inflation();
			index_salary(manager);
			index_salary(reporter);
			index_salary(tutor);
			index_salary(freelancer);
			next_month();
		}
		calc_net_worth(vera);
		calc_net_worth(anton);
		steal_data(vera, average_vera);
		steal_data(anton, average_anton);
	}
	normalize(average_vera, numbers_of_simulations);
	normalize(average_anton, numbers_of_simulations);
	print_final_table(average_vera, average_anton);
}


int main()
{
	choose_log_mod();
	if (log_mode == -1) {
		A_B_test();
	}
	else{
		personData vera = create_vera();
		personData anton = create_anton();
		int total_months = 25 * 12;
		for (int step = 0; step < total_months; step++) {
			print_year_header();
			check_crisis();
			simulate_month(vera);
			simulate_month(anton);
			apply_global_inflation();

			index_salary(manager);
			index_salary(reporter);
			index_salary(tutor);
			index_salary(freelancer);
			print_yearly_checkpoint(vera, anton);
			next_month();
		}
		calc_net_worth(vera);
		calc_net_worth(anton);
		print_final_table(vera, anton);
	}
	return 0;
}