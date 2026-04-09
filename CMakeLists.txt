cmake_minimum_required(VERSION 3.16)
project(SignalCore VERSION 0.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
  nlohmann_json
  URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
)
FetchContent_MakeAvailable(nlohmann_json)

find_package(SQLite3 REQUIRED)

include_directories(include)

add_executable(signalcore
    src/main.cpp
    src/parser.cpp
    src/rule_engine.cpp
    src/detector.cpp
    src/database.cpp
    src/output.cpp
)

target_link_libraries(signalcore
    PRIVATE
    nlohmann_json::nlohmann_json
    SQLite::SQLite3
)
