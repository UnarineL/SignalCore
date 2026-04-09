#ifndef DETECTOR_H
#define DETECTOR_H

#include "event.h"
#include "rule_engine.h"
#include <unordered_map>
#include <vector>

class Detector {
public:
    explicit Detector(const RuleEngine& rules);

    void processEvent(const Event& event);
    const std::vector<Alert>& getAlerts() const;

private:
    const RuleEngine& rules;
    std::unordered_map<std::string, int> failedLoginCounts;
    std::vector<Alert> alerts;

    void raiseAlert(const Event& event, const std::string& message, const std::string& severity);
};

#endif
