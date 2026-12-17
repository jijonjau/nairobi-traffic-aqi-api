#include "core/DataCollector.h"
#include "db/Database.h"
#include <chrono>
#include <iostream>
#include <thread>

int main() {
  DataCollector collector;
  Database db("data/traffic.db");

  while (true) {
    AqiReading r = collector.fetchNairobiAqi();
    std::cout << r.location << " PM2.5: " << r.pm25 << std::endl;
    db.saveAqi(r);
    std::this_thread::sleep_for(std::chrono::minutes(5));
  }
}