#ifndef OUTPUT_H
#define OUTPUT_H

#include "event.h"
#include <string>
#include <vector>

class OutputWriter {
public:
    bool writeAlertsToJson(const std::vector<Alert>& alerts, const std::string& path) const;
};

#endif
