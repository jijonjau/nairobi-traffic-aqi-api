#pragma once
#include "core/DataCollector.h"
#include <string>
#include <vector>

class Database {
public:
  Database(const std::string &path);
  void saveAqi(const AqiReading &r);
  void saveCongestion(int score, const std::string &level);
  std::vector<double> getLastAqi(int n);

private:
  std::string dbPath;
};