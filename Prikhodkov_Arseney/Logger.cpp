#include "Logger.h"
#include "Person.h"
#include "BankAccount.h"
#include "EventManager.h"
#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>
#include <vector>
#include <string>

using json = nlohmann::json;


std::string category_to_string(TransactionCategory category) {
    switch (category) {
        case TransactionCategory::salary:
            return "salary";

        case TransactionCategory::royalty:
            return "royalty";

        case TransactionCategory::trading:
            return "trading";

        case TransactionCategory::gift:
            return "gift";

        case TransactionCategory::transport:
            return "transport";

        case TransactionCategory::food:
            return "food";

        case TransactionCategory::medicine:
            return "medicine";

        case TransactionCategory::entertainment:
            return "entertainment";

        case TransactionCategory::sport:
            return "sport";

        default:
            return "other";
    }
}

std::string deduction_type_to_string(DeductionType type) {
    switch (type) {
        case DeductionType::medical:
            return "medical";

        case DeductionType::sport:
            return "sport";

        default:
            return "other";
    }
}


void Logger::log_person_state(
    const Person& person,
    const BankAccount& account,
    int month,
    int year
) {
    json data;

    data["month"] = month;
    data["year"] = year;
    data["age"] = person.age;
    data["experience"] = person.experience;
    data["balance"] = account.get_balance();

    std::ofstream file("logs/person.json");

    file << data.dump(4);
}


void Logger::log_step(
    const EventResults& results,
    int month,
    int year
) {
    json data;

    data["month"] = month;
    data["year"] = year;
    data["passes"] = results.passes;
    data["is_dead"] = results.is_dead;

    std::ofstream file(
        "logs/simulation_log.jsonl",
        std::ios::app
    );

    file << data.dump() << '\n';
}


void Logger::log_transaction(const std::vector<Transaction>& transactions) {
    json data = json::array();

    for (const auto& transaction : transactions) {
        json item;

        item["id"] = transaction.id;
        item["amount"] = transaction.ammount;
        item["month"] = transaction.month;
        item["year"] = transaction.year;

        item["type"] =
            transaction.type == TransactionType::income
            ? "income"
            : "expense";

        item["category"] = category_to_string(transaction.category);

        item["sender_inn"] = transaction.sender_inn;
        item["receiver_inn"] = transaction.reciever_inn;

        data.push_back(item);
    }

    std::ofstream file("logs/transactions.json");

    file << data.dump(4);
}


void Logger::log_comments(std::vector<std::string>& messages) {
    std::ofstream file("logs/comments.txt", std::ios::app);

    for (const auto& message : messages) {
        file << message << '\n';
    }

    file << '\n' << '\n';

    file.close();
}


void Logger::clear_comments() {
    std::ofstream file("logs/comments.txt", std::ios::trunc);
}


void Logger::clear_simulation_logs() {
    std::ofstream file("logs/comments.txt", std::ios::trunc);
}

void Logger::log_tax_history(const std::vector<TaxYear>& years) {
    json data = json::array();

    for (const TaxYear& year : years) {
        json item;

        item["year"] = year.get_year();
        item["taxable_income"] = year.get_taxable_income();
        item["tax_withheld"] = year.get_tax_withheld();
        item["deduction_amount"] = year.get_deduction_amount();
        item["tax_after_deduction"] = year.get_tax_after_deduction();
        item["refund"] = year.get_refund();
        item["is_closed"] = year.get_is_closed();

        json deductions = json::array();

        for (TaxDeduction deduction : year.get_deductions()) {
            json deduction_item;

            deduction_item["id"] = deduction.get_id();
            deduction_item["type"] = deduction_type_to_string(deduction.get_type());
            deduction_item["amount"] = deduction.get_amount();
            deduction_item["month"] = deduction.get_month();
            deduction_item["year"] = deduction.get_year();
            deduction_item["is_used"] = deduction.get_is_used();

            deductions.push_back(deduction_item);
        }

        item["deductions"] = deductions;

        data.push_back(item);
    }

    std::ofstream file("logs/tax_history.json");

    if (!file.is_open()) {
    std::cerr << "Failed to open tax_history.json\n";
    return;
    }

    file << data.dump(4);
}