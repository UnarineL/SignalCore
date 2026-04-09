#ifndef EVENT_H
#define EVENT_H

#include <string>

struct Event {
    std::string rawLine;
    std::string level;
    std::string action;
    std::string user;
    std::string timestamp;
};

struct Alert {
    std::string message;
    std::string severity;
    std::string user;
    std::string timestamp;
};

#endif
