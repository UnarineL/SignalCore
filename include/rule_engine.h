#ifndef RULE_ENGINE_H
#define RULE_ENGINE_H

#include <string>
#include <unordered_map>

class RuleEngine {
public:
    bool loadRules(const std::string& filepath);

    int getFailedLoginThreshold() const;
    int getTimeWindowSeconds() const;
    std::string getSeverity(const std::string& ruleName) const;

private:
    int failedLoginThreshold = 5;
    int timeWindowSeconds = 60;
    std::unordered_map<std::string, std::string> severities;
};

#endif
