#ifndef USER_DEFINE_H
#define USER_DEFINE_H

// Camera pins
#define PWDN_GPIO_NUM     -1
#define RESET_GPIO_NUM    6
#define XCLK_GPIO_NUM     10
#define SIOD_GPIO_NUM     40
#define SIOC_GPIO_NUM     39

#define Y9_GPIO_NUM       41
#define Y8_GPIO_NUM       11
#define Y7_GPIO_NUM       12
#define Y6_GPIO_NUM       14
#define Y5_GPIO_NUM       16
#define Y4_GPIO_NUM       18
#define Y3_GPIO_NUM       17
#define Y2_GPIO_NUM       15
#define VSYNC_GPIO_NUM    38
#define HREF_GPIO_NUM     5
#define PCLK_GPIO_NUM     13

// Board IOs
#define NEOPIXEL_BATTERY_PIN 4
#define NEOPIXEL_BATTERY_NUMBER 1
#define ADC_BATTERY_PIN 1
#define LIGHTS_PIN 43
#define MAX_VOLTAGE 4.2  // Maximum expected battery voltage (adjust according to your battery)
#define MIN_VOLTAGE 3.5  // Minimum acceptable battery voltage (adjust according to your battery)

// Battery percentage thresholds for neopixel color changes
#define BATTERY_RED_THRESHOLD 20
#define BATTERY_YELLOW_THRESHOLD 50

// Headlight power levels
#define HIGH_BEAM_POWER 100
#define LOW_BEAM_POWER 50

// Motors pins
#define RIGHT_MOTOR_FWD 2
#define RIGHT_MOTOR_BWD 45
#define LEFT_MOTOR_FWD 44
#define LEFT_MOTOR_BWD 42

// button pin
#define BUTTON_PIN 0

// Neopixel brightness levels
#define NEOPIXEL_BRIGHTNESS 100 // Adjust brightness (0-255)

// DEBUG
#define DEBUG 1
#define MOTOR_LOG 0   // 1 = print joystick/duty-cycle lines from Moteur (very spammy)

// Failsafe: stop the motors if no controller message arrives for this long (ms)
#define COMMAND_TIMEOUT_MS 500

// ---------------- OFFLINE / BENCH-TEST MODE ----------------
// 1 = no controller needed: ESP-NOW is skipped, IMU values are printed on Serial,
//     and the BOOT button (GPIO0) toggles a fake "drive forward" so you can watch
//     the motors get cut when you flip the car. Set to 0 for normal operation.
#define OFFLINE_MODE 1
#define OFFLINE_TEST_SPEED 30   // % duty for the fake drive in offline mode

// ---------------- SSD1306 OLED SCREEN (shares the IMU's I2C bus) ----------------
#define OLED_I2C_ADDR 0x3D   // your scan found 0x3D (most boards use 0x3C or 0x3D)
#define OLED_WIDTH 128
#define OLED_HEIGHT 64       // use 32 if your screen is the thin 128x32 type
#define ECRAN_INTERVAL_MS 250

// ---------------- BMI323 ACCELEROMETER ----------------
// I2C pins of the IMU. -1 = board default Wire pins. SET THESE TO YOUR WIRING.
#define IMU_SDA_PIN 40
#define IMU_SCL_PIN 39
// Flip Z sign to -1 if the chip is mounted upside-down on the car (upright must read ~ +1.0 g)
#define IMU_Z_SIGN 1
// Upright & still = Z ~ +1 g, upside-down = Z ~ -1 g
#define FLIP_THRESHOLD_G  0.77f   // below this = flipped (about 120 deg of tilt)
#define FLIP_RECOVER_G     0.87f   // above this = upright again (hysteresis)
#define FLIP_CONFIRM_SAMPLES  4   // x 50 ms = 200 ms before cutting motors
#define FLIP_RECOVER_SAMPLES 10   // x 50 ms = 500 ms before re-enabling
#define CLIGNOTEMENT_PERIODE_MS 250   // flash speed when flipped (on/off every 250 ms)
#define COULEUR_CHUTE 0xFF00FF        // neopixel colour while flashing (magenta)

#endif // USER_DEFINE_H