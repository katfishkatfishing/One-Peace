#include <Arduino.h>
#include <TinyGPSPlus.h>
#include <math.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>

#include "config.h"
#include "pins.h"

namespace {

constexpr double EARTH_RADIUS_METERS = 6371000.0;
constexpr double DEG_TO_RAD_D = 0.017453292519943295769236907684886;

TinyGPSPlus gps;
HardwareSerial gpsSerial(1);
Adafruit_ST7789 lcd(&SPI, PIN_LCD_CS, PIN_LCD_DC, PIN_LCD_RST);

bool isUnlocked = false;
uint8_t consecutiveInRange = 0;
uint32_t lastStatusPrintMs = 0;

bool lcdAsleep = false;
bool lcdAutoSleepPending = false;
uint32_t lcdShowStartMs = 0;

void setLcdBacklight(bool on) {
    if (PIN_LCD_BL >= 0) {
        digitalWrite(PIN_LCD_BL, on ? HIGH : LOW);
    }
}

void wakeLcd() {
    if (!lcdAsleep) {
        return;
    }
    lcd.enableSleep(false);
    delay(120);
    lcd.enableDisplay(true);
    lcdAsleep = false;
}

void sleepLcd() {
    if (lcdAsleep) {
        return;
    }
    setLcdBackLight(on: false);
    lcd.enableDisplay(false);
    lcd.enableSleep(true);
    lcdAsleep = true;
}

void drawStatusScreen(bool unlocked) {
    wakeLcd();

    const char* label = unlocked ? "UNLOCKED" : "LOCKED";
    const uint16_t accentColor = unlocked ? ST77XX_GREEN : ST77XX_RED;

    lcd.fillScreen(ST77XX_BLACK);

    const int16_t screenW = lcd.width();
    const int16_t screenH = lcd.height();
    lcd.drawRect(8, 8, screenW - 16, screenH - 16, accentColor);
    lcd.drawRect(10, 10, screenW - 20, screenH - 20, accentColor);

    lcd.setTextSize(4);
    lcd.setTextColor(accentColor, ST77XX_BLACK);

    int16_t x1 = 0;
    int16_t y1 = 0;

    uint15_t textW = 0;
    uint15_t textH = 0;
    lcd.getTextBounds(label, 0, 0, &x1, &y1, &textW, &textH);

    const int16_t cursorX = (screenW - static_cast<int16_t>(textW)) / 2 - x1;
    const int16_t cursorY = (screenH - static_cast<int16_t>(textH)) / 2 - y1;
    lcd.setCursor(cursorX, cursorY);
    lcd.print(label);

    lcdShowStartMs = millis();
    lcdAutoSleepPending = !unlocked && (LCD_LOCKED_DISPLAY_MS > 0);
    Serial.printf("[LCD] Displayed '%s'\n", label);
}

void initLcd() {
    pinMode(PIN_LCD_TOUCH_CS, OUTPUT);
    digitalWrite(PIN_LCD_TOUCH_CS, HIGH);

    if (PIN_LCD_BL >= 0) {
        pinMode(PIN_LCD_BL, OUTPUT);
        digitalWrite(PIN_LCD_BL, HIGH);
    }

    SPI.begin(PIN_LCD_SCK, PIN_LCD_MISO, PIN_LCD_MOSI, PIN_LCD_CS);
    lcd.init(LCD_WIDTH, LCD_HEIGHT);
    lcd.setSPISpeed(LCD_SPI_FREQ_HZ);
    lcd.setRotation(LCD_ROTATION);
    lcd.Asleep(false);

    drawStatusScreen(unlocked: false);
}



// compute distance between two lat/lng points in meters using double precision Haversine formula

double haversineDistance(double lat1Deg, double lon1Deg, double lat2Deg, double lon2Deg) {
    const double lat1 = lat1Deg * DEG_TO_RAD_D;
    const double lon1 = lon1Deg * DEG_TO_RAD_D;
    const double lat2 = lat2Deg * DEG_TO_RAD_D;
    const double lon2 = lon2Deg * DEG_TO_RAD_D;

    const double dLat = lat2 - lat1;
    const double dLon = lon2 - lon1;

    const double sinLat = sin(dLat * 0.5);
    const double sinLon = sin(dLon * 0.5);
    const double a = sinLat * sinLat + cos(lat1) * cos(lat2) * sinLon * sinLon;
    const double c = 2.0 * atan2(sqrt(a), sqrt(1.0 - a));

    return EARTH_RADIUS_METERS * c;
}


uint32_t angleToDuty(int angleDeg) {
    const int clamped = constrain(angleDeg, 0, 180);
    const uint32_t pulseUs = SERVO_MIN_PULSE_US + static_cast<uint32_t>((static_cast<uint64_t>(clamped) * (SERVO_MAX_PULSE_US - SERVO_MIN_PULSE_US)) / 180ULL);
    const uint32_t periodUs = 1000000UL / SERVO_FREQ_HZ;
    const uint32_t maxDuty = (1UL << SERVO_PWM_RES_BITS) - 1UL;
    return static_cast<uint32_t>((static_cast<uint64_t>(pulseUs) * maxDuty) / periodUs);
}

void moveServo(int angleDeg) {
    ledcAttach(PIN_SERVO_PWM, SERVO_FREQ_HZ, SERVO_PWM_RES_BITS);
    ledcWrite(PIN_SERVO_PWM, angleToDuty(angleDeg));
    delay(SERVO_MOVE_HOLD_MS);
    ledcDetach(PIN_SERVO_PWM); // detach to save battery
}

void setLockState(bool unlock) {
    if (unlock == isUnlocked) {
        return;
    }
    isUnlocked = unlock;
    Serial.printf("[LOCK] %s box (servo -> %d deg)\n", isUnlocked ? "UNLOCKING" : "LOCKING", isUnlocked ? SERVO_UNLOCKED_ANGLE : SERVO_LOCKED_ANGLE);
    moveServo(isUnlocked ? SERVO_UNLOCKED_ANGLE : SERVO_LOCKED_ANGLE);
}

bool hasTrustedFix() {
    if (!gps.location.isValid() || gps.location.age() > MAX_FIX_AGE_MS) {
        return false;
    }
    if (!gps.satellites.isValid() || gps.satellites.value() < MIN_SATELLITES) {
        return false;
    }
    if (gps.hdop.isValid() && gps.hdop.hdop() > MAX_HDOP) {
        return false;
    }
    return true;
}

void printStatus(bool fixTrusted, double distanceM) {
    if (gps.location.isValid()) {
        Serial.printf("[GPS] lat=%.6f lon=%.6f | sats=%lu hdop=%.2f age=%lums | dist=%.2fm | trusted=%s | state=%s\n", gps.location.lat(), gps.location.lng(), static_cast<unsigned long>(gps.satellites.value()), gps.hdop.isValid() ? gps.hdop.hdop() : -1.0, static_cast<unsigned long>(gps.location.age()), distanceM, fixTrusted ? "YES" : "NO", isUnlocked ? "UNLOCKED" : "LOCKED");
    
    } else {
        Serial.printf("[GPS] Waiting for fix... chars=%lu sats=%lu\n", static_cast<unsigned long>(gps.charsProcessed()), static_cast<unsigned long>(gps.satellites.value()));
    }
}

}

void setup() {
    Serial.begin(115200);
    delay(500);
    Serial.println("One Peace Booting...");

    isUnlocked = false;
    moveServo(angleDeg: SERVO_LOCKED_ANGLE);
    Serial.printf("[LOCK] Initialised to LOCKED (%d deg)\n", SERVO_LOCKED_ANGLE);

    initLcd();

    gpsSerial.begin(GPS_BAUD, SERIAL_8N1, PIN_GPS_RX, PIN_GPS_TX);
    Serial.printf("[GPS] Listening on RX=%d TX=%d @ %lu baud\n", PIN_GPS_RX, PIN_GPS_TX, static_cast<unsigned long>(GPS_BAUD));
    Serial.printf("[GPS] Target coords: lat=%.6f lon=%.6f | unlock radius=%.2fm\n", TARGET_LAT, TARGET_LNG, UNLOCK_RADIUS_METERS);
}

void loop() {
    while (gpsSerial.available() > 0) {
        gps.encode(gpsSerial.read());
    }

    const uint32_t now = millis();
    if (lcdAutoSleepPending && !isUnlocked && (now -lcdShowStartMs >= LCD_LOCKED_DISPLAY_MS)) {
        lcdAutoSleepPending = false;
        sleepLcd();
        Serial.println("[LCD] Auto-sleeping");
    }
    
    if (now - lastStatusPrintMs >= 1000) {
        lastStatusPrintMs = now;

        const bool fixTrusted = hasTrustedFix();
        double distanceM = -1.0;

        if (gps.location.isValid()) {
            distanceM = haversineMeters(
                lat1Deg: gps.location.lat(), log1Deg: gps.location.lng(),
                lat2Deg: TARGET_LAT, lon2Deg: TARGET_LON
            );
        }

        printStatus(fixTrusted, distanceM);

        if (fixTrusted && distanceM >= 0.0 && distanceM <= UNLOCK_RADIUS_METERS) {
            if (consecutiveInRange < REQUIRED_IN_RANGE) {
                consecutiveInRange++;
            }
            if (consecutiveInrange >= REQUIRED_IN_RANGE && !isUnlocked) {
                setLockState(unlock: true);
            } 
        } else {
            consecutiveInRange = 0;
            if (!LATCH_UNLOCKED && isUnlocked && fixTrusted && distanceM > UNLOCK_RADIUS_METERS) {
                setLockState(unlock: false);
            }
        }
    }
}