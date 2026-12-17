cmake_minimum_required(VERSION 3.15)
project(nairobi-traffic-aqi-api)

set(CMAKE_CXX_STANDARD 17)

add_executable(api
  src/main.cpp
  src/core/DataCollector.cpp
  src/db/Database.cpp
  src/core/CongestionCalculator.cpp
  src/api/ApiServer.cpp
  src/utils/Env.cpp
)

target_include_directories(api PRIVATE include)

find_package(CURL REQUIRED)
target_link_libraries(api CURL::libcurl)

find_package(SQLite3 REQUIRED)
target_link_libraries(api CURL::libcurl SQLite3::SQLite3)