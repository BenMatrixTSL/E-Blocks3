/*
  TouchExample - Touch screen example for EB3Display library
  
  This example demonstrates:
  - Reading touch input
  - Displaying touch coordinates
  - Drawing at touch locations
  
  Compatible with Arduino Mega 2560 and ESP32S3
  
  IMPORTANT: UART Channel Selection
  - Arduino Mega 2560: Use Serial3 (UART channel 3)
  - ESP32S3: Use Serial2 (UART channel 2)
*/

#include <EB3Display.h>

// Select the correct UART for your board
#if defined(ARDUINO_AVR_MEGA2560)
  // Arduino Mega 2560: Use Serial3 (UART channel 3)
  EB3Display display(Serial3);
  
#elif defined(ARDUINO_ARCH_ESP32)
  // ESP32S3: Use Serial2 (UART channel 2)
  const int DISPLAY_RX_PIN = 18;  // ESP32S3 pin connected to display TX
  const int DISPLAY_TX_PIN = 17;  // ESP32S3 pin connected to display RX
  EB3Display display(Serial2);
  
#else
  // Default to Serial (for other boards)
  EB3Display display(Serial);
#endif

void setup() {
#if defined(ARDUINO_ARCH_ESP32)
  // For ESP32S3, configure Serial2 with pins and baud rate
  Serial2.begin(115200, SERIAL_8N1, DISPLAY_RX_PIN, DISPLAY_TX_PIN);
#endif

  // Initialize display
  display.begin();
  
  // Set colors
  display.setBackgroundColor(0, 0, 0);      // Black background
  display.setForegroundColor(255, 255, 255); // White foreground
  
  // Clear display
  display.clearDisplay();
  
  // Print instructions
  display.printText("Touch the screen!", 10, 10, 0, false);
  display.printText("X: 0", 10, 30, 0, false);
  display.printText("Y: 0", 10, 50, 0, false);
}

void loop() {
  // Check if screen was touched
  if (display.touchCheck()) {
    // Get touch coordinates
    uint16_t touchX = display.touchReadX();
    uint16_t touchY = display.touchReadY();
    
    // Draw a small circle at touch location
    display.setForegroundColor(255, 0, 0); // Red
    display.drawCircle(touchX, touchY, 10, false, true);
    
    // Update coordinate display
    display.setForegroundColor(0, 0, 0); // Black to erase
    display.drawRectangle(50, 30, 200, 45, false, true);
    display.drawRectangle(50, 50, 200, 65, false, true);
    
    display.setForegroundColor(255, 255, 255); // White
    char xText[20];
    char yText[20];
    sprintf(xText, "X: %d", touchX);
    sprintf(yText, "Y: %d", touchY);
    display.printText(xText, 10, 30, 0, false);
    display.printText(yText, 10, 50, 0, false);
    
    // Small delay to avoid multiple detections
    delay(200);
  }
  
  // Small delay in main loop
  delay(10);
}

