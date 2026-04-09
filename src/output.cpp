#include "output.h"
#include <fstream>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

bool OutputWriter::writeAlertsToJson(const std::vector<Alert>& alerts, const std::string& path) const {
    json output = json::array();

    for (const auto& alert : alerts) {
        output.push_back({
            {"message", alert.message},
            {"severity", alert.severity},
            {"user", alert.user},
            {"timestamp", alert.timestamp}
        });
    }

    std::ofstream file(path);
    if (!file.is_open()) {
        return false;
    }

    file << output.dump(4);
    return true;
}
