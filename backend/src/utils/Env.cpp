#include "utils/Env.h"
#include <fstream>

std::string getEnv(const std::string &key) {
  std::ifstream f(".env");
  std::string line;
  while (std::getline(f, line)) {
    if (line.rfind(key + "=", 0) == 0)
      return line.substr(key.size() + 1);
  }
  return "";
}