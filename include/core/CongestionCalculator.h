#pragma once
#include <string>

struct CongestionResult {
  int score;
  std::string level;
};

CongestionResult calculateCongestion(double pm25);