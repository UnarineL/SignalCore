#include "parser.h"
#include <regex>

std::optional<Event> Parser::parseLine(const std::string& line) const {
    static const std::regex pattern(
        R"((\S+)\s+\[(\w+)\]\s+(.+?)\s+for user\s+([A-Za-z0-9_\-]+))"
    );

    std::smatch matches;
    if (!std::regex_match(line, matches, pattern)) {
        return std::nullopt;
    }

    Event event;
    event.rawLine = line;
    event.timestamp = matches[1];
    event.level = matches[2];
    event.action = matches[3];
    event.user = matches[4];
    return event;
}
