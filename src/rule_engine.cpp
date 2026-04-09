#include "rule_engine.h"
#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

bool RuleEngine::loadRules(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "Failed to open rules file: " << filepath << std::endl;
        return false;
    }

    json j;
    file >> j;

    failedLoginThreshold = j.value("failed_login_threshold", 5);
    timeWindowSeconds = j.value("time_window_seconds", 60);

    if (j.contains("severities") && j["severities"].is_object()) {
        for (auto& [key, value] : j["severities"].items()) {
            severities[key] = value.get<std::string>();
        }
    }

    return true;
}

int RuleEngine::getFailedLoginThreshold() const {
    return failedLoginThreshold;
}

int RuleEngine::getTimeWindowSeconds() const {
    return timeWindowSeconds;
}

std::string RuleEngine::getSeverity(const std::string& ruleName) const {
    auto it = severities.find(ruleName);
    if (it != severities.end()) {
        return it->second;
    }
    return "LOW";
}
