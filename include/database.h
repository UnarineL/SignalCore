#ifndef DATABASE_H
#define DATABASE_H

#include "event.h"
#include <sqlite3.h>
#include <string>

class Database {
public:
    Database();
    ~Database();

    bool open(const std::string& path);
    bool initialize();
    bool insertAlert(const Alert& alert);

private:
    sqlite3* db;
};

#endif
