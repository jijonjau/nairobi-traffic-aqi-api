#include "core/CongestionCalculator.h"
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

    auto c = calculateCongestion(r.pm25);
    db.saveCongestion(c.score, c.level);

    auto last = db.getLastAqi(2);
    if (last.size() == 2) {
      std::string trend = last[0] > last[1]   ? "Rising"
                          : last[0] < last[1] ? "Falling"
                                              : "Stable";
      std::cout << "Trend: " << trend << " | Congestion: " << c.score << " "
                << c.level << std::endl;
    }
    std::this_thread::sleep_for(std::chrono::minutes(5));
  }
}