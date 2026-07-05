#pragma once

#include "aircraft.h"

// Fetches aircraft within radiusNm of (centerLat, centerLon) from adsb.fi.
// Fills up to maxOut entries in out[] and returns the count found, or -1 on
// any request/parse failure (distinct from a valid "0 aircraft nearby").
int fetchAircraft(Aircraft *out, int maxOut, double centerLat, double centerLon, double radiusNm);
