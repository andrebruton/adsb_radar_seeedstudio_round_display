#include "driver.h"
#include "config.h"
#include "aircraft.h"
#include "display.h"
#include "wifi_manager.h"
#include "adsb_client.h"

enum State {
  STATE_BOOT,
  STATE_WIFI_CONNECTING,
  STATE_FETCHING,
  STATE_RADAR
};

static State state = STATE_BOOT;
static unsigned long stateEnteredAt = 0;
static unsigned long lastFetchAt = 0;
static Aircraft aircraft[MAX_AIRCRAFT];
static int aircraftCount = 0;

static void enterState(State newState) {
  state = newState;
  stateEnteredAt = millis();
}

void setup() {
  initDisplay();
  enterState(STATE_BOOT);
}

void loop() {
  switch (state) {
    case STATE_BOOT: {
      drawBootScreen();
      if (millis() - stateEnteredAt > 1500) {
        beginWifiConnect();
        enterState(STATE_WIFI_CONNECTING);
      }
      break;
    }

    case STATE_WIFI_CONNECTING: {
      if (isWifiConnected()) {
        drawStatus("WiFi connected");
        enterState(STATE_FETCHING);
      } else if (millis() - stateEnteredAt > WIFI_CONNECT_TIMEOUT_MS) {
        drawStatus("WiFi failed", "retrying...");
        delay(1000);
        beginWifiConnect();
        enterState(STATE_WIFI_CONNECTING);
      } else {
        drawStatus("Connecting to WiFi...");
        delay(250);
      }
      break;
    }

    case STATE_FETCHING: {
      drawStatus("Fetching aircraft...");
      aircraftCount = fetchAircraft(aircraft, MAX_AIRCRAFT, CENTER_LAT, CENTER_LON, RADIUS_NM);

      if (aircraftCount < 0) {
        drawStatus("Fetch failed", "retrying...");
        delay(2000);
        if (!isWifiConnected()) {
          beginWifiConnect();
          enterState(STATE_WIFI_CONNECTING);
        }
        // else stay in STATE_FETCHING and retry next loop
      } else {
        drawRadar(aircraft, aircraftCount);
        lastFetchAt = millis();
        enterState(STATE_RADAR);
      }
      break;
    }

    case STATE_RADAR: {
      if (!isWifiConnected()) {
        beginWifiConnect();
        enterState(STATE_WIFI_CONNECTING);
      } else if (millis() - lastFetchAt > POLL_INTERVAL_MS) {
        enterState(STATE_FETCHING);
      } else {
        delay(200);
      }
      break;
    }
  }
}
