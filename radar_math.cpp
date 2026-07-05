#include <Arduino.h>
#include "radar_math.h"

static const double EARTH_RADIUS_NM = 3440.065;

double distanceNm(double lat1, double lon1, double lat2, double lon2) {
  double phi1 = radians(lat1);
  double phi2 = radians(lat2);
  double dPhi = radians(lat2 - lat1);
  double dLambda = radians(lon2 - lon1);

  double a = sin(dPhi / 2) * sin(dPhi / 2) +
             cos(phi1) * cos(phi2) * sin(dLambda / 2) * sin(dLambda / 2);
  double c = 2 * atan2(sqrt(a), sqrt(1 - a));
  return EARTH_RADIUS_NM * c;
}

double bearingDeg(double lat1, double lon1, double lat2, double lon2) {
  double phi1 = radians(lat1);
  double phi2 = radians(lat2);
  double dLambda = radians(lon2 - lon1);

  double y = sin(dLambda) * cos(phi2);
  double x = cos(phi1) * sin(phi2) - sin(phi1) * cos(phi2) * cos(dLambda);
  double theta = degrees(atan2(y, x));
  return fmod(theta + 360.0, 360.0);
}

void projectToScreen(double distanceNm, double bearingDeg, double radiusNm,
                      int radarRadiusPx, int centerX, int centerY,
                      int &outX, int &outY) {
  double scale = (distanceNm / radiusNm) * radarRadiusPx;
  double bearingRad = radians(bearingDeg);
  outX = centerX + (int)round(scale * sin(bearingRad));
  outY = centerY - (int)round(scale * cos(bearingRad));
}
