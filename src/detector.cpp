#include "detector.h"

Detector::Detector(const RuleEngine& rules) : rules(rules) {}

void Detector::processEvent(const Event& event) {
    if (event.action != "Failed login") {
        return;
    }

    failedLoginCounts[event.user]++;

    if (failedLoginCounts[event.user] >= rules.getFailedLoginThreshold()) {
        std::string ruleName = (event.user.find("service") != std::string::npos)
            ? "service_account_burst"
            : "failed_login_burst";

        std::string severity = rules.getSeverity(ruleName);

        raiseAlert(
            event,
            "Possible brute force detected for user '" + event.user + "'",
            severity
        );

        failedLoginCounts[event.user] = 0;
    }
}

const std::vector<Alert>& Detector::getAlerts() const {
    return alerts;
}

void Detector::raiseAlert(const Event& event, const std::string& message, const std::string& severity) {
    alerts.push_back(Alert{message, severity, event.user, event.timestamp});
}
