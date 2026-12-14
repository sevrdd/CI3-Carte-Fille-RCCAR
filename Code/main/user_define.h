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
#define MAX_VOLTAGE 4.2  
#define MIN_VOLTAGE 3.5  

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
#define NEOPIXEL_BRIGHTNESS 100 

// DEBUG
#define DEBUG 1
#define MOTOR_LOG 0 

#define COMMAND_TIMEOUT_MS 500

// ---------------- OFFLINE / BENCH-TEST MODE ----------------
#define OFFLINE_MODE 1
#define OFFLINE_TEST_SPEED 30   // % test speed (press boot button in offline mode to try it out)

// ---------------- SSD1306 OLED SCREEN (shares the IMU's I2C bus) ----------------
#define OLED_I2C_ADDR 0x3D   
#define OLED_WIDTH 128
#define OLED_HEIGHT 64       
#define ECRAN_INTERVAL_MS 250

// ---------------- BMI323 ACCELEROMETER ----------------
#define IMU_SDA_PIN 40
#define IMU_SCL_PIN 39
#define IMU_Z_SIGN 1
#define TILT_LIMIT_DEG    40.0f  
#define TILT_RECOVER_DEG  30.0f   
#define ACC_NORME_MIN_G  0.7f
#define ACC_NORME_MAX_G  1.3f
#define FLIP_CONFIRM_SAMPLES  4   
#define FLIP_RECOVER_SAMPLES 10  
#define CLIGNOTEMENT_PERIODE_MS 250   
#define COULEUR_CHUTE 0xFF00FF        

#endif // USER_DEFINE_H