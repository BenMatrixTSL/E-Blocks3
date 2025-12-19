/*
  ShapesExample - Drawing shapes with EB3Display library
  
  This example demonstrates drawing various shapes:
  - Rectangles (filled and outline)
  - Rounded rectangles
  - Circles
  - Ellipses
  - Arcs
  - Lines
  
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
  
  // Set black background
  display.setBackgroundColor(0, 0, 0);
  display.clearDisplay();
  
  // Draw filled rectangle
  display.setForegroundColor(255, 0, 0); // Red
  display.drawRectangle(10, 10, 100, 80, false, true);
  
  // Draw rectangle outline
  display.setForegroundColor(0, 255, 0); // Green
  display.drawRectangle(120, 10, 210, 80, true, false);
  
  // Draw rounded rectangle (filled)
  display.setForegroundColor(0, 0, 255); // Blue
  display.drawRoundedRectangle(10, 100, 150, 180, 20, false, true);
  
  // Draw rounded rectangle (outline)
  display.setForegroundColor(255, 255, 0); // Yellow
  display.drawRoundedRectangle(160, 100, 300, 180, 15, true, false);
  
  // Draw filled circle
  display.setForegroundColor(255, 0, 255); // Magenta
  display.drawCircle(50, 250, 30, false, true);
  
  // Draw circle outline
  display.setForegroundColor(0, 255, 255); // Cyan
  display.drawCircle(150, 250, 30, true, false);
  
  // Draw filled ellipse
  display.setForegroundColor(255, 128, 0); // Orange
  display.drawEllipse(250, 250, 40, 25, false, true);
  
  // Draw ellipse outline
  display.setForegroundColor(128, 255, 0); // Yellow-green
  display.drawEllipse(350, 250, 35, 20, true, false);
  
  // Draw an arc (quarter circle)
  display.setForegroundColor(255, 255, 255); // White
  display.drawArc(50, 350, 40, 0, 90, 0, false, true);
  
  // Draw lines
  display.setForegroundColor(128, 128, 128); // Gray
  display.drawLine(200, 250, 300, 350);
  display.drawLine(300, 250, 200, 350);
}

void loop() {
  // Nothing to do in loop for this example
  delay(1000);
}

