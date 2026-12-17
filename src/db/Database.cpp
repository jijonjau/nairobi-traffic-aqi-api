#include "db/Database.h"
#include <iostream>
#include <sqlite3.h>

Database::Database(const std::string &path) : dbPath(path) {
  sqlite3 *db;
  sqlite3_open(path.c_str(), &db);
  const char *sql = "CREATE TABLE IF NOT EXISTS aqi (location TEXT, pm25 REAL, "
                    "created_at DATETIME DEFAULT CURRENT_TIMESTAMP);";

  sqlite3_exec(db,
               "CREATE TABLE IF NOT EXISTS congestion ("
               "id INTEGER PRIMARY KEY AUTOINCREMENT,"
               "score INTEGER NOT NULL,"
               "level TEXT NOT NULL,"
               "timestamp DATETIME DEFAULT CURRENT_TIMESTAMP);",
               nullptr, nullptr, nullptr);

  sqlite3_exec(db, sql, nullptr, nullptr, nullptr);
  sqlite3_close(db);
}

void Database::saveAqi(const AqiReading &r) {
  sqlite3 *db;
  sqlite3_open(dbPath.c_str(), &db);
  std::string sql = "INSERT INTO aqi (location, pm25) VALUES ('" + r.location +
                    "', " + std::to_string(r.pm25) + ");";
  sqlite3_exec(db, sql.c_str(), nullptr, nullptr, nullptr);
  sqlite3_close(db);
  std::cout << "Saved to DB: " << r.pm25 << std::endl;
}

void Database::saveCongestion(int score, const std::string &level) {
  sqlite3 *db;
  sqlite3_open(dbPath.c_str(), &db);
  std::string sql = "INSERT INTO congestion (score, level) VALUES (" +
                    std::to_string(score) + ", '" + level + "');";
  sqlite3_exec(db, sql.c_str(), nullptr, nullptr, nullptr);
  sqlite3_close(db);
}

std::vector<double> Database::getLastAqi(int n) {
  sqlite3 *db;
  sqlite3_open(dbPath.c_str(), &db);
  std::vector<double> values;
  std::string sql = "SELECT pm25 FROM aqi ORDER BY rowid DESC LIMIT " +
                    std::to_string(n) + ";";
  sqlite3_exec(
      db, sql.c_str(),
      [](void *data, int cols, char **vals, char **) {
        auto *v = (std::vector<double> *)data;
        v->push_back(std::stod(vals[0]));
        return 0;
      },
      &values, nullptr);
  sqlite3_close(db);
  return values;
}