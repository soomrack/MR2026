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