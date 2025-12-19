/*
  TouchDebugExample - Debug version to check touch data reception
  
  This example helps diagnose touch issues by printing received data
  to the Serial Monitor. Use this to verify data is coming from the display.
  
  IMPORTANT: UART Channel Selection
  - Arduino Mega 2560: Use Serial3 (UART channel 3)
  - ESP32S3: Use Serial2 (UART channel 2)
  
  Connect to Serial Monitor at 115200 baud to see debug output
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
  // Initialize Serial Monitor for debugging
  Serial.begin(115200);
  delay(1000);
  Serial.println("EB3Display Touch Debug Example");
  Serial.println("================================");
  
#if defined(ARDUINO_ARCH_ESP32)
  // For ESP32S3, configure Serial2 with pins and baud rate
  Serial2.begin(115200, SERIAL_8N1, DISPLAY_RX_PIN, DISPLAY_TX_PIN);
  Serial.print("Serial2 configured on pins RX=");
  Serial.print(DISPLAY_RX_PIN);
  Serial.print(", TX=");
  Serial.println(DISPLAY_TX_PIN);
#else
  Serial.println("Using Serial3 for display communication");
#endif

  // Initialize display
  Serial.println("Initializing display...");
  display.begin();
  Serial.println("Display initialized!");
  
  // Set colors
  display.setBackgroundColor(0, 0, 0);      // Black background
  display.setForegroundColor(255, 255, 255); // White foreground
  
  // Clear display
  display.clearDisplay();
  
  // Print instructions
  display.printText("Touch Debug Mode", 10, 10, 0, false);
  display.printText("Check Serial Monitor", 10, 30, 0, false);
  display.printText("X: 0", 10, 50, 0, false);
  display.printText("Y: 0", 10, 70, 0, false);
  
  Serial.println("Ready! Touch the screen and watch Serial Monitor for data.");
  Serial.println();
}

void loop() {
  // Check if screen was touched
  Serial.print("Checking touch... ");
  
  if (display.touchCheck()) {
    // Get touch coordinates
    uint16_t touchX = display.touchReadX();
    uint16_t touchY = display.touchReadY();
    
    Serial.print("TOUCH DETECTED! X=");
    Serial.print(touchX);
    Serial.print(", Y=");
    Serial.println(touchY);
    
    // Draw a small circle at touch location
    display.setForegroundColor(255, 0, 0); // Red
    display.drawCircle(touchX, touchY, 10, false, true);
    
    // Update coordinate display
    display.setForegroundColor(0, 0, 0); // Black to erase
    display.drawRectangle(50, 50, 200, 65, false, true);
    display.drawRectangle(50, 70, 200, 85, false, true);
    
    display.setForegroundColor(255, 255, 255); // White
    char xText[20];
    char yText[20];
    sprintf(xText, "X: %d", touchX);
    sprintf(yText, "Y: %d", touchY);
    display.printText(xText, 10, 50, 0, false);
    display.printText(yText, 10, 70, 0, false);
    
    // Small delay to avoid multiple detections
    delay(200);
  } else {
    Serial.println("No touch");
  }
  
  // Small delay in main loop
  delay(100);  // Longer delay for easier reading in Serial Monitor
}

