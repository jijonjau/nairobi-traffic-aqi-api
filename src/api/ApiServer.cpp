#include "api/ApiServer.h"
#include "db/Database.h"
#include "third_party/httplib.h"
#include "utils/Env.h"
#include <fstream>
#include <iostream>

void ApiServer::start(const std::string &dbPath) {
  httplib::Server svr;

  svr.Get("/api/aqi", [dbPath](const auto &, auto &res) {
    Database db(dbPath);
    res.set_content(db.getLatestAqiJson(), "application/json");
  });
  svr.Get("/api/traffic", [dbPath](const auto &, auto &res) {
    Database db(dbPath);
    res.set_content(db.getLatestCongestionJson(), "application/json");
  });

  std::string host = getEnv("API_HOST");
  int port = std::stoi(getEnv("API_PORT"));
  std::cout << "API on http://" << host << ":" << port << std::endl;
  svr.listen(host.c_str(), port);
}