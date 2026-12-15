#include "db/Database.h"
#include <iostream>
#include <sqlite3.h>

Database::Database(const std::string &path) : dbPath(path) {
  sqlite3 *db;
  sqlite3_open(path.c_str(), &db);
  const char *sql = "CREATE TABLE IF NOT EXISTS aqi (location TEXT, pm25 REAL, "
                    "created_at DATETIME DEFAULT CURRENT_TIMESTAMP);";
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