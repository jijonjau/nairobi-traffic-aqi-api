#pragma once
#include "core/DataCollector.h"
#include <string>

class Database {
public:
  Database(const std::string &path);
  void saveAqi(const AqiReading &r);

private:
  std::string dbPath;
};