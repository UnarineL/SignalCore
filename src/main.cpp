#include "database.h"
#include "detector.h"
#include "output.h"
#include "parser.h"
#include "rule_engine.h"

#include <fstream>
#include <iostream>
#include <string>

int main() {
    const std::string rulesPath = "config/rules.json";
    const std::string logPath = "logs/sample.log";
    const std::string databasePath = "signalcore.db";
    const std::string alertJsonPath = "alerts.json";

    RuleEngine ruleEngine;
    if (!ruleEngine.loadRules(rulesPath)) {
        std::cerr << "Using default rules.\n";
    }

    Database database;
    if (!database.open(databasePath) || !database.initialize()) {
        std::cerr << "Database setup failed.\n";
        return 1;
    }

    Detector detector(ruleEngine);
    Parser parser;

    std::ifstream logFile(logPath);
    if (!logFile.is_open()) {
        std::cerr << "Failed to open log file: " << logPath << std::endl;
        return 1;
    }

    std::string line;
    while (std::getline(logFile, line)) {
        auto eventOpt = parser.parseLine(line);
        if (!eventOpt.has_value()) {
            std::cout << "Skipping unrecognized log line: " << line << std::endl;
            continue;
        }

        detector.processEvent(eventOpt.value());
    }

    const auto& alerts = detector.getAlerts();
    for (const auto& alert : alerts) {
        database.insertAlert(alert);
    }

    OutputWriter writer;
    if (!writer.writeAlertsToJson(alerts, alertJsonPath)) {
        std::cerr << "Failed to write alerts to JSON.\n";
    }

    std::cout << "\n=== Alerts Generated ===\n";
    if (alerts.empty()) {
        std::cout << "No alerts generated.\n";
    } else {
        for (const auto& alert : alerts) {
            std::cout << "[" << alert.severity << "] " << alert.message << "\n";
        }
    }

    std::cout << "\nSQLite database: " << databasePath << "\n";
    std::cout << "JSON export: " << alertJsonPath << "\n";

    return 0;
}
