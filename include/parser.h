#ifndef PARSER_H
#define PARSER_H

#include "event.h"
#include <optional>
#include <string>

class Parser {
public:
    std::optional<Event> parseLine(const std::string& line) const;
};

#endif
