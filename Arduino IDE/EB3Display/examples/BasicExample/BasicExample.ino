/*
  BasicExample - Basic example for EB3Display library
  
  This example demonstrates:
  - Initializing the display
  - Setting colors
  - Drawing basic shapes
  - Printing text
  - Reading touch input
  
  Compatible with Arduino Mega 2560 and ESP32S3
  
  IMPORTANT: UART Channel Selection
  - Arduino Mega 2560: Use Serial3 (UART channel 3)
  - ESP32S3: Use Serial2 (UART channel 2)
*/

#include <EB3Display.h>

// Select the correct UART for your board
#if defined(ARDUINO_AVR_MEGA2560)
  // Arduino Mega 2560: Use Serial3 (UART channel 3)
  // Connect display TX to pin 14 (RX3)
  // Connect display RX to pin 15 (TX3)
  EB3Display display(Serial3);
  
#elif defined(ARDUINO_ARCH_ESP32)
  // ESP32S3: Use Serial2 (UART channel 2)
  // You can change these pin numbers to match your wiring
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

  // Initialize the display
  display.begin();
  
  // Set colors
  display.setBackgroundColor(0, 0, 0);      // Black background
  display.setForegroundColor(255, 255, 255); // White foreground
  
  // Clear the display
  display.clearDisplay();
  
  // Draw some shapes
  // Draw a filled rectangle
  display.setForegroundColor(255, 0, 0);    // Red
  display.drawRectangle(10, 10, 100, 60, false, true);
  
  // Draw a circle outline
  display.setForegroundColor(0, 255, 0);    // Green
  display.drawCircle(200, 100, 50, true, false);
  
  // Draw a filled circle
  display.setForegroundColor(0, 0, 255);    // Blue
  display.drawCircle(300, 100, 40, false, true);
  
  // Draw a line
  display.setForegroundColor(255, 255, 0);  // Yellow
  display.drawLine(10, 150, 200, 200);
  
  // Print text
  display.setForegroundColor(255, 255, 255); // White
  display.printText("Hello World!", 10, 250, 0, false);
  
  // Print a number
  display.printNumber(12345, 10, 270, 0, false);
  
  // Print a float
  display.printFloat(3.14159, 2, 10, 290, 0, false);
}

void loop() {
  // Check if screen was touched
  if (display.touchCheck()) {
    // Get touch coordinates
    uint16_t touchX = display.touchReadX();
    uint16_t touchY = display.touchReadY();
    
    // Draw a small circle at touch location
    display.setForegroundColor(255, 0, 255); // Magenta
    display.drawCircle(touchX, touchY, 5, false, true);
    
    // Small delay to avoid multiple detections
    delay(100);
  }
  
  // Small delay in main loop
  delay(10);
}

