#pragma once

// target coords (can place anywhere in the world, but do remember to update the puzzles!)
constexpr double TARGET_LAT = 45.0;
constexpr double TARGET_LNG = -100.0;

constexpr double UNLOCK_RADIUS_METERS = 5.0;

constexpr uint32_t MIN_SATELLITES = 4;
constexpr double MIN_HDOP = 5.0;
constexpr uint32_t MAX_FIX_AGE_MS =3000;
constexpr uint8_t REQUIRED_GPS_RANGE = 3;

constexpr uint32_t SERVO_FREQ_HZ = 50;
constexpr uint32_t SERVO_PWM_RES_BITS = 14;
constexpr uint8_t SERVO_MIN_PULSE_US = 500;
constexpr uint8_t SERVO_MAX_PULSE_US = 2500;

constexpr int SERVO_LOCKED_ANGLE = 0;
constexpr int SERVO_UNLOCKED_ANGLE = 90;
constexpr uint32_t SERVO_MOVE_HOLD_MS = 1500;

constexpr bool LATCH_UNLOCKED = true;

constexpr uint16_t LCD_WIDTH = 240;
constexpr uint16_t LCD_HEIGHT = 320;
constexpr uint8_t LCD_ROTATION = 1;
constexpr uint32_t LCD_SPI_FREQ_HZ = 20000000; // 20 MHz
constexpr uint32_t LCD_LOCKED_DISPLAY_MS = 3000;