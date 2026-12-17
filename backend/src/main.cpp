#include "api/ApiServer.h"
#include "core/CongestionCalculator.h"
#include "core/DataCollector.h"
#include "db/Database.h"
#include "utils/Env.h"
#include <chrono>
#include <iostream>
#include <thread>

int main() {
  DataCollector collector;
  Database db("data/traffic.db");

  ApiServer api;
  std::thread apiThread([&]() { api.start("data/traffic.db"); });

  while (true) {
    AqiReading r = collector.fetchNairobiAqi();
    db.saveAqi(r);
    auto c = calculateCongestion(r.pm25);
    db.saveCongestion(c.score, c.level);
    std::this_thread::sleep_for(std::chrono::minutes(5));
  }
}