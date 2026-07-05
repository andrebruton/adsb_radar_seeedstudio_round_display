#include <Arduino.h>
#include <TFT_eSPI.h>
#include "display.h"
#include "config.h"
#include "radar_math.h"

static TFT_eSPI tft = TFT_eSPI();

void initDisplay() {
  tft.init();
  tft.setRotation(0);
  tft.fillScreen(TFT_BLACK);
}

void drawBootScreen() {
  tft.fillScreen(TFT_BLACK);
  tft.setTextDatum(MC_DATUM);

  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(3);
  tft.drawString(PROGRAM_NAME, SCREEN_CENTER_X, SCREEN_CENTER_Y - 20);

  tft.setTextSize(2);
  tft.drawString(String("v") + PROGRAM_VERSION, SCREEN_CENTER_X, SCREEN_CENTER_Y + 20);
}

static void statusDotPosition(int &x, int &y) {
  double angleRad = radians(STATUS_DOT_ANGLE_DEG);
  x = SCREEN_CENTER_X + (int)round(STATUS_DOT_RADIUS_PX * sin(angleRad));
  y = SCREEN_CENTER_Y - (int)round(STATUS_DOT_RADIUS_PX * cos(angleRad));
}

void drawFetchingIndicator() {
  int x, y;
  statusDotPosition(x, y);
  tft.fillCircle(x, y, STATUS_DOT_SIZE_PX, TFT_GREEN);
}

void drawFetchFailedIndicator() {
  int x, y;
  statusDotPosition(x, y);
  tft.fillCircle(x, y, STATUS_DOT_SIZE_PX, TFT_RED);
}

void drawStatus(const char *line1, const char *line2) {
  tft.fillScreen(TFT_BLACK);
  tft.setTextDatum(MC_DATUM);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(1);

  tft.drawString(line1, SCREEN_CENTER_X, SCREEN_CENTER_Y - (line2 ? 8 : 0));
  if (line2) {
    tft.drawString(line2, SCREEN_CENTER_X, SCREEN_CENTER_Y + 8);
  }
}

void drawRadar(Aircraft *list, int count) {
  tft.fillScreen(TFT_BLACK);

  tft.drawCircle(SCREEN_CENTER_X, SCREEN_CENTER_Y, RADAR_RADIUS_PX, TFT_DARKGREY);
  tft.drawCircle(SCREEN_CENTER_X, SCREEN_CENTER_Y, RADAR_RADIUS_PX * 2 / 3, TFT_DARKGREY);
  tft.drawCircle(SCREEN_CENTER_X, SCREEN_CENTER_Y, RADAR_RADIUS_PX / 3, TFT_DARKGREY);

  tft.setTextDatum(MC_DATUM);
  tft.setTextSize(1);
  tft.setTextColor(TFT_DARKGREY, TFT_BLACK);
  tft.drawString("N", SCREEN_CENTER_X, SCREEN_CENTER_Y - RADAR_RADIUS_PX - 8);
  tft.drawString("S", SCREEN_CENTER_X, SCREEN_CENTER_Y + RADAR_RADIUS_PX + 8);
  tft.drawString("E", SCREEN_CENTER_X + RADAR_RADIUS_PX + 8, SCREEN_CENTER_Y);
  tft.drawString("W", SCREEN_CENTER_X - RADAR_RADIUS_PX - 8, SCREEN_CENTER_Y);

  tft.fillCircle(SCREEN_CENTER_X, SCREEN_CENTER_Y, 3, TFT_YELLOW);

  tft.setTextDatum(TL_DATUM);
  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  for (int i = 0; i < count; i++) {
    int x, y;
    projectToScreen(list[i].distanceNm, list[i].bearingDeg, RADIUS_NM,
                     RADAR_RADIUS_PX, SCREEN_CENTER_X, SCREEN_CENTER_Y, x, y);
    double headingRad = radians(list[i].track);
    int hx = x + (int)round(sin(headingRad) * HEADING_LINE_LEN_PX);
    int hy = y - (int)round(cos(headingRad) * HEADING_LINE_LEN_PX);
    tft.drawLine(x, y, hx, hy, TFT_GREEN);

    tft.fillCircle(x, y, 3, TFT_GREEN);
    if (list[i].callsign[0] != '\0') {
      tft.drawString(list[i].callsign, x + 4, y + 4);
    }
  }
}
