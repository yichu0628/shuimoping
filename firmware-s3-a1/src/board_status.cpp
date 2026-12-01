#include "board_status.h"
#if defined(BOARD_PROFILE_WAVESHARE_S3_LCD_147B)
#include <Adafruit_ST7789.h>

// Separate software SPI bus: does not change the e-paper SPI pins.
// The LCD's CS line is routed to GPIO42 on the Waveshare board.
static Adafruit_ST7789 lcd(42, 41, 45, 40, 39);
static bool ready = false;
static bool refreshOk = true;

void boardStatus(const char *title, const char *detail) {
    if (!ready) return;
    lcd.fillScreen(ST77XX_BLACK);
    lcd.setTextWrap(true);
    lcd.setCursor(10, 12);
    lcd.setTextSize(2);
    lcd.setTextColor(ST77XX_CYAN);
    lcd.println("InkSight S3");
    lcd.setCursor(10, 50);
    lcd.setTextColor(ST77XX_WHITE);
    lcd.println(title);
    lcd.setCursor(10, 90);
    lcd.setTextSize(1);
    lcd.println(detail);
}

void boardStatusInit() {
    pinMode(46, OUTPUT);
    digitalWrite(46, LOW);
    lcd.init(172, 320);
    lcd.setRotation(1);
    lcd.invertDisplay(true);
    ready = true;
    boardStatus("Starting", "USB power / A1 candidate firmware");
    digitalWrite(46, HIGH);
}

void boardRefreshBegin() {
    refreshOk = true;
    boardStatus("Refreshing...", "Please wait for the BUSY signal.");
}
void boardRefreshFailed(const char *detail) {
    refreshOk = false;
    boardStatus("Refresh ERROR", detail);
}
bool boardRefreshOk() { return refreshOk; }
void boardRefreshEnd() {
    if (refreshOk)
        boardStatus("Refresh DONE", "BUSY completed. Check image and colors.");
}
#endif
