# SignalCore v2

SignalCore is a modular C++ event intelligence engine for ingesting operational logs, parsing events, applying configurable detection rules, generating severity-based alerts, persisting results to SQLite, and exporting alerts to JSON.

## Features

- Structured log parsing
- Rule-driven failed login detection
- Severity-based alert generation
- SQLite alert persistence
- JSON alert export
- Clean modular architecture
- Ready for future REST API and streaming upgrades

## Project Structure

```text
signalcore_v2/
├── CMakeLists.txt
├── .gitignore
├── README.md
├── config/
│   └── rules.json
├── docs/
│   └── architecture.md
├── include/
│   ├── database.h
│   ├── detector.h
│   ├── event.h
│   ├── output.h
│   ├── parser.h
│   └── rule_engine.h
├── logs/
│   └── sample.log
└── src/
    ├── database.cpp
    ├── detector.cpp
    ├── main.cpp
    ├── output.cpp
    ├── parser.cpp
    └── rule_engine.cpp
```

## Build

```bash
mkdir build
cd build
cmake ..
cmake --build .
./signalcore
```

## Example Output

```text
=== Alerts Generated ===
[HIGH] Possible brute force detected for user 'admin'
[MEDIUM] Possible brute force detected for user 'serviceacct'
```

## CV Description

**SignalCore – Real-Time Event Intelligence Engine (C++)**
- Built a modular C++ event intelligence engine to ingest and analyse operational log events.
- Implemented structured parsing, configurable detection logic, severity scoring, JSON reporting, and SQLite persistence.
- Designed the solution for future expansion into real-time monitoring, API integration, and AI-driven analytics.
