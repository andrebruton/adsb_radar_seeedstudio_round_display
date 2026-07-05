#pragma once

struct Aircraft {
  char hex[8];
  char callsign[9];
  double lat;
  double lon;
  int altBaro;
  double track;
  double gs;
  double distanceNm;
  double bearingDeg;
};
