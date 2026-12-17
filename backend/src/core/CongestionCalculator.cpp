#include "core/CongestionCalculator.h"
#include <algorithm>

CongestionResult calculateCongestion(double pm25) {
  int score = std::min(100, (int)(pm25 * 2));
  std::string level = score < 30   ? "Low"
                      : score < 60 ? "Moderate"
                      : score < 80 ? "High"
                                   : "Severe";
  return {score, level};
}