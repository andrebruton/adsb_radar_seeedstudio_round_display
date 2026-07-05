#pragma once

#include "aircraft.h"

void initDisplay();
void drawBootScreen();
void drawStatus(const char *line1, const char *line2 = nullptr);
void drawRadar(Aircraft *list, int count);
void drawFetchingIndicator();
void drawFetchFailedIndicator();
