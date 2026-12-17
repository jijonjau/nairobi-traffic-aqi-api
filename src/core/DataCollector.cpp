#include "core/DataCollector.h"
#include <curl/curl.h>
#include <iostream>

static size_t WriteCb(void *c, size_t s, size_t n, void *u) {
  ((std::string *)u)->append((char *)c, s * n);
  return s * n;
}

AqiReading DataCollector::fetchNairobiAqi() {
  CURL *curl = curl_easy_init();
  std::string res;
  curl_easy_setopt(
      curl, CURLOPT_URL,
      // "https://api.openaq.org/v3/locations?coordinates=-1.2921,36.8219&radius=10000"
      "https://air-quality-api.open-meteo.com/v1/"
      "air-quality?latitude=-1.2921&longitude=36.8219&hourly=pm2_5");
  curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCb);
  curl_easy_setopt(curl, CURLOPT_WRITEDATA, &res);
  curl_easy_perform(curl);
  // std::cout << res.substr(0, 500) << std::endl; // first 500 chars
  curl_easy_cleanup(curl);

  // Find pm2_5 array
  auto pos = res.find("\"pm2_5\":[");
  if (pos == std::string::npos)
    return {"Nairobi", 0};

  auto start = pos + 9; // after "["
  auto end = res.find("]", start);
  std::string arr = res.substr(start, end - start);

  // Take last value (most recent hour)
  auto lastComma = arr.rfind(",");
  std::string lastVal =
      (lastComma == std::string::npos) ? arr : arr.substr(lastComma + 1);
  double pm25 = std::stod(lastVal);

  return {"Nairobi", pm25};
}