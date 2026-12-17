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

std::string Database::getLatestAqiJson() {
  sqlite3 *db;
  sqlite3_open(dbPath.c_str(), &db);
  std::string json = "{}";
  sqlite3_exec(
      db, "SELECT pm25, created_at FROM aqi ORDER BY rowid DESC LIMIT 1;",
      [](void *d, int, char **v, char **) {
        std::string *j = (std::string *)d;
        *j = "{\"pm25\":" + std::string(v[0]) + ",\"created_at\":\"" + v[1] +
             "\"}";
        return 0;
      },
      &json, nullptr);
  sqlite3_close(db);
  return json;
}

std::string Database::getLatestCongestionJson() {
  sqlite3 *db;
  sqlite3_open(dbPath.c_str(), &db);
  std::string json = "{}";
  sqlite3_exec(
      db, "SELECT score, level FROM congestion ORDER BY id DESC LIMIT 1;",
      [](void *d, int, char **v, char **) {
        std::string *j = (std::string *)d;
        *j = "{\"score\":" + std::string(v[0]) + ",\"level\":\"" + v[1] + "\"}";
        return 0;
      },
      &json, nullptr);
  sqlite3_close(db);
  return json;
}
