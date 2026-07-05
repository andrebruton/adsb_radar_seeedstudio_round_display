#pragma once

// Great-circle distance between two points, in nautical miles.
double distanceNm(double lat1, double lon1, double lat2, double lon2);

// Initial bearing from point 1 to point 2, in degrees (0-360, 0 = north).
double bearingDeg(double lat1, double lon1, double lat2, double lon2);

// Projects a (distance, bearing) pair from the radar center onto screen
// pixel coordinates, north-up, for a radar of the given range and pixel radius.
void projectToScreen(double distanceNm, double bearingDeg, double radiusNm,
                      int radarRadiusPx, int centerX, int centerY,
                      int &outX, int &outY);
