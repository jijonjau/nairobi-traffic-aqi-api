#pragma once
#include <string>

struct AqiReading {
  std::string location;
  double pm25;
};

class DataCollector {
public:
  AqiReading fetchNairobiAqi();
};