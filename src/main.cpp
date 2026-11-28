
#include <Arduino.h>
#include <WiFi.h>
#include <TFT_eSPI.h>

// =============================================
// WIFI SIGNAL SNIFFER
// Created by DIY Elektronics
// ESP32 + 2.8 inch ILI9341 TFT
// =============================================

TFT_eSPI tft = TFT_eSPI();

#define SCREEN_W 320
#define SCREEN_H 240

#define SCAN_INTERVAL 5000
#define MAX_DISPLAY_NETWORKS 5

unsigned long lastScan = 0;

int networkCount = 0;
int strongestNetwork = -1;
int strongestRSSI = -100;

// Colors
#define BG_COLOR       TFT_BLACK
#define HEADER_COLOR   TFT_CYAN
#define TEXT_COLOR     TFT_WHITE
#define GREEN_COLOR    TFT_GREEN
#define YELLOW_COLOR   TFT_YELLOW
#define RED_COLOR      TFT_RED
#define PANEL_COLOR    0x2104

// =============================================
// SIGNAL COLOR
// =============================================

uint16_t signalColor(int rssi) {
    if (rssi >= -55) return GREEN_COLOR;
    if (rssi >= -70) return YELLOW_COLOR;
    return RED_COLOR;
}

// =============================================
// SECURITY TYPE
// =============================================

String securityType(wifi_auth_mode_t encryption) {
    if (encryption == WIFI_AUTH_OPEN) {
        return "OPEN";
    }
    return "SECURED";
}

// =============================================
// SIGNAL BAR
// =============================================

void drawSignalBar(int x, int y, int rssi) {

    int bars = 0;

    if (rssi >= -50) bars = 5;
    else if (rssi >= -60) bars = 4;
    else if (rssi >= -70) bars = 3;
    else if (rssi >= -80) bars = 2;
    else bars = 1;

    uint16_t color = signalColor(rssi);

    for (int i = 0; i < 5; i++) {

        int height = 4 + (i * 4);

        if (i < bars) {
            tft.fillRect(
                x + (i * 7),
                y + 20 - height,
                5,
                height,
                color
            );
        } else {
            tft.drawRect(
                x + (i * 7),
                y + 20 - height,
                5,
                height,
                TFT_DARKGREY
            );
        }
    }
}

// =============================================
// DASHBOARD HEADER
// =============================================

void drawHeader() {

    tft.fillScreen(BG_COLOR);

    tft.fillRect(0, 0, SCREEN_W, 34, 0x001F);

    tft.setTextColor(TFT_WHITE, 0x001F);
    tft.drawCentreString("WIFI SIGNAL SNIFFER", 160, 7, 2);

    tft.drawFastHLine(0, 35, SCREEN_W, TFT_CYAN);

    tft.setTextColor(TFT_CYAN, BG_COLOR);
    tft.drawString("DIY ELEKTRONICS", 8, 43, 2);
}

// =============================================
// SCAN STATUS
// =============================================

void drawScanStatus() {

    tft.fillRect(0, 65, SCREEN_W, 24, BG_COLOR);

    tft.setTextColor(TFT_WHITE, BG_COLOR);
    tft.drawString("Networks:", 8, 68, 2);

    tft.setTextColor(TFT_GREEN, BG_COLOR);
    tft.drawNumber(networkCount, 105, 68, 2);

    tft.setTextColor(TFT_WHITE, BG_COLOR);
    tft.drawString("Strongest:", 165, 68, 2);

    if (strongestNetwork >= 0) {
        tft.setTextColor(signalColor(strongestRSSI), BG_COLOR);
        tft.drawNumber(strongestRSSI, 260, 68, 2);
    } else {
        tft.setTextColor(TFT_RED, BG_COLOR);
        tft.drawString("--", 260, 68, 2);
    }
}

// =============================================
// NETWORK LIST
// =============================================

void drawNetworkList() {

    tft.fillRect(0, 94, SCREEN_W, 132, BG_COLOR);

    tft.setTextColor(TFT_CYAN, BG_COLOR);
    tft.drawString("NETWORK", 8, 96, 1);
    tft.drawString("CH", 190, 96, 1);
    tft.drawString("RSSI", 220, 96, 1);
    tft.drawString("SEC", 275, 96, 1);

    tft.drawFastHLine(5, 110, 310, TFT_DARKGREY);

    if (networkCount <= 0) {
        tft.setTextColor(TFT_YELLOW, BG_COLOR);
        tft.drawCentreString("No networks found", 160, 145, 2);
        return;
    }

    int displayCount = min(networkCount, MAX_DISPLAY_NETWORKS);

    for (int i = 0; i < displayCount; i++) {

        int y = 115 + (i * 22);

        String ssid = WiFi.SSID(i);

        if (ssid.length() == 0) {
            ssid = "<Hidden>";
        }

        if (ssid.length() > 20) {
            ssid = ssid.substring(0, 19) + "~";
        }

        int rssi = WiFi.RSSI(i);
        int channel = WiFi.channel(i);

        uint16_t color = signalColor(rssi);

        if (i == strongestNetwork) {
            tft.fillRoundRect(3, y - 2, 314, 20, 3, 0x2104);
            tft.drawRoundRect(3, y - 2, 314, 20, 3, TFT_GREEN);
        }

        tft.setTextColor(color, BG_COLOR);
        tft.drawString(ssid, 8, y, 1);

        tft.setTextColor(TFT_WHITE, BG_COLOR);
        tft.drawNumber(channel, 193, y, 1);

        tft.setTextColor(color, BG_COLOR);
        tft.drawNumber(rssi, 220, y, 1);

        String security = securityType(WiFi.encryptionType(i));

        tft.setTextColor(
            security == "OPEN" ? TFT_YELLOW : TFT_LIGHTGREY,
            BG_COLOR
        );

        tft.drawString(security, 275, y, 1);

        drawSignalBar(305, y, rssi);
    }
}

// =============================================
// FOOTER
// =============================================

void drawFooter() {

    tft.drawFastHLine(0, 228, SCREEN_W, TFT_DARKGREY);

    tft.setTextColor(TFT_CYAN, BG_COLOR);
    tft.drawString("AUTO SCAN: 5 SEC", 8, 231, 1);

    tft.setTextColor(TFT_WHITE, BG_COLOR);
    tft.drawRightString("2.4 GHz ESP32", 312, 231, 1);
}

// =============================================
// WIFI SCAN
// =============================================

void scanWiFiNetworks() {

    tft.fillRect(0, 65, SCREEN_W, 24, BG_COLOR);

    tft.setTextColor(TFT_YELLOW, BG_COLOR);
    tft.drawCentreString("SCANNING WIFI NETWORKS...", 160, 68, 2);

    WiFi.scanDelete();

    int result = WiFi.scanNetworks(false, true);

    networkCount = 0;
    strongestNetwork = -1;
    strongestRSSI = -100;

    if (result >= 0) {

        networkCount = result;

        for (int i = 0; i < networkCount; i++) {

            int rssi = WiFi.RSSI(i);

            if (rssi > strongestRSSI) {
                strongestRSSI = rssi;
                strongestNetwork = i;
            }
        }
    }

    drawScanStatus();
    drawNetworkList();
    drawFooter();

    lastScan = millis();

    WiFi.scanDelete();
}

// =============================================
// SETUP
// =============================================

void setup() {

    Serial.begin(115200);

    // Backlight
    ledcSetup(0, 5000, 8);
    ledcAttachPin(21, 0);
    ledcWrite(0, 255);

    // Display
    tft.init();
    tft.setRotation(1);
    tft.fillScreen(BG_COLOR);

    drawHeader();

    tft.setTextColor(TFT_YELLOW, BG_COLOR);
    tft.drawCentreString("Starting Wi-Fi scanner...", 160, 120, 2);

    // Start Wi-Fi radio without connecting
    WiFi.mode(WIFI_STA);
    WiFi.disconnect();

    delay(500);

    scanWiFiNetworks();
}

// =============================================
// MAIN LOOP
// =============================================

void loop() {

    if (millis() - lastScan >= SCAN_INTERVAL) {
        scanWiFiNetworks();
    }

    delay(50);
}
