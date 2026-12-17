#pragma once
#include "core/DataCollector.h"
#include <string>
#include <vector>

class Database {
public:
  Database(const std::string &path);
  void saveAqi(const AqiReading &r);
  void saveCongestion(int score, const std::string &level);
  std::string getLatestAqiJson();
  std::string getLatestCongestionJson();

private:
  std::string dbPath;
};