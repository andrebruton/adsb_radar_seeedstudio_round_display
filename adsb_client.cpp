#include <Arduino.h>
#include <string.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "adsb_client.h"
#include "radar_math.h"

static const char *ADSB_HOST = "opendata.adsb.fi";

static void copyField(char *dest, size_t destSize, const char *src) {
  if (!src) src = "";
  strncpy(dest, src, destSize - 1);
  dest[destSize - 1] = '\0';
}

int fetchAircraft(Aircraft *out, int maxOut, double centerLat, double centerLon, double radiusNm) {
  WiFiClientSecure client;
  client.setInsecure();

  char url[160];
  snprintf(url, sizeof(url), "https://%s/api/v3/lat/%.6f/lon/%.6f/dist/%.0f",
           ADSB_HOST, centerLat, centerLon, radiusNm);

  HTTPClient http;
  if (!http.begin(client, url)) {
    return -1;
  }

  int httpCode = http.GET();
  if (httpCode != HTTP_CODE_OK) {
    http.end();
    return -1;
  }

  // Only keep the fields we actually use, so the parsed document stays small
  // even when adsb.fi returns dozens of aircraft.
  JsonDocument filter;
  filter["ac"][0]["hex"] = true;
  filter["ac"][0]["flight"] = true;
  filter["ac"][0]["lat"] = true;
  filter["ac"][0]["lon"] = true;
  filter["ac"][0]["alt_baro"] = true;
  filter["ac"][0]["track"] = true;
  filter["ac"][0]["gs"] = true;

  JsonDocument doc;
  DeserializationError err = deserializeJson(doc, http.getStream(), DeserializationOption::Filter(filter));
  http.end();

  if (err) {
    return -1;
  }

  JsonArray ac = doc["ac"].as<JsonArray>();
  int count = 0;
  for (JsonObject a : ac) {
    if (count >= maxOut) break;
    if (!a["lat"].is<double>() || !a["lon"].is<double>()) continue;

    Aircraft &entry = out[count];
    copyField(entry.hex, sizeof(entry.hex), a["hex"] | "");
    copyField(entry.callsign, sizeof(entry.callsign), a["flight"] | "");
    entry.lat = a["lat"];
    entry.lon = a["lon"];
    // alt_baro is sometimes the string "ground" instead of a number.
    entry.altBaro = a["alt_baro"].is<int>() ? a["alt_baro"].as<int>() : 0;
    entry.track = a["track"] | 0.0;
    entry.gs = a["gs"] | 0.0;
    entry.distanceNm = distanceNm(centerLat, centerLon, entry.lat, entry.lon);
    entry.bearingDeg = bearingDeg(centerLat, centerLon, entry.lat, entry.lon);

    count++;
  }

  return count;
}
