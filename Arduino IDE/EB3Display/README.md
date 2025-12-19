# EB3Display Library

A simple Arduino library for controlling E-Blocks 3 Graphical Touchscreen Display via Serial communication. Compatible with Arduino Mega 2560 and ESP32S3.

## Features

- Simple and beginner-friendly API
- Drawing functions: rectangles, circles, ellipses, arcs, lines, pixels
- Text printing: strings, numbers, and floats
- Touch screen support
- Color control (foreground and background)
- Display orientation control
- Backlight brightness control
- Bitmap and QR code support

## Installation

1. Copy the `EB3Display` folder to your Arduino `libraries` folder
2. Restart the Arduino IDE
3. The library will appear in the Sketch > Include Library menu

## Quick Start

### Arduino Mega 2560 (UART Channel 3)

```cpp
#include <EB3Display.h>

// Use Serial3 (UART channel 3) on Arduino Mega
// Connect display TX to pin 14 (RX3)
// Connect display RX to pin 15 (TX3)
EB3Display display(Serial3);

void setup() {
  display.begin();
  display.setBackgroundColor(0, 0, 0);      // Black
  display.setForegroundColor(255, 255, 255); // White
  display.clearDisplay();
  display.printText("Hello World!", 10, 10);
}

void loop() {
  // Your code here
}
```

### ESP32S3 (UART Channel 2)

```cpp
#include <EB3Display.h>

// Use Serial2 (UART channel 2) on ESP32S3
// You can change these pin numbers to match your wiring
const int DISPLAY_RX_PIN = 18;  // ESP32S3 pin connected to display TX
const int DISPLAY_TX_PIN = 17;  // ESP32S3 pin connected to display RX
EB3Display display(Serial2);

void setup() {
  // Configure Serial2 with pins and baud rate
  Serial2.begin(115200, SERIAL_8N1, DISPLAY_RX_PIN, DISPLAY_TX_PIN);
  
  display.begin();
  display.setBackgroundColor(0, 0, 0);      // Black
  display.setForegroundColor(255, 255, 255); // White
  display.clearDisplay();
  display.printText("Hello World!", 10, 10);
}

void loop() {
  // Your code here
}
```

### Automatic Board Detection

You can also use automatic board detection in your code:

```cpp
#include <EB3Display.h>

// Automatically select the correct UART
#if defined(ARDUINO_AVR_MEGA2560)
  EB3Display display(Serial3);  // Mega uses Serial3
#elif defined(ARDUINO_ARCH_ESP32)
  const int DISPLAY_RX_PIN = 18;
  const int DISPLAY_TX_PIN = 17;
  EB3Display display(Serial2);  // ESP32S3 uses Serial2
#else
  EB3Display display(Serial);   // Default for other boards
#endif

void setup() {
#if defined(ARDUINO_ARCH_ESP32)
  Serial2.begin(115200, SERIAL_8N1, DISPLAY_RX_PIN, DISPLAY_TX_PIN);
#endif
  display.begin();
  // ... rest of your code
}
```

## Basic Functions

### Initialization
- `begin()` - Initialize the display (must be called first)

### Display Control
- `clearDisplay()` - Clear the entire display
- `setDisplayOrientation(orientation)` - Set display rotation (0-3)
- `setBacklightBrightness(brightness)` - Set backlight (0-255)

### Colors
- `setForegroundColor(red, green, blue)` - Set drawing color (0-255 each)
- `setBackgroundColor(red, green, blue)` - Set background color (0-255 each)

### Drawing Shapes
- `drawPixel(x, y)` - Draw a single pixel
- `drawLine(x1, y1, x2, y2)` - Draw a line
- `drawRectangle(x1, y1, x2, y2, transparent, solid)` - Draw rectangle
- `drawRoundedRectangle(x1, y1, x2, y2, radius, transparent, solid)` - Draw rounded rectangle
- `drawCircle(x, y, radius, transparent, solid)` - Draw circle
- `drawEllipse(x, y, xRadius, yRadius, transparent, solid)` - Draw ellipse
- `drawArc(x, y, radius, startAngle, endAngle, resolution, transparent, solid)` - Draw arc

### Text
- `printText(text, x, y, font, transparent)` - Print text string
- `printNumber(number, x, y, font, transparent)` - Print integer
- `printFloat(number, decimals, x, y, font, transparent)` - Print float

### Touch Screen
- `touchCheck()` - Check if screen was touched (returns true/false)
- `touchReadX()` - Get X coordinate of last touch
- `touchReadY()` - Get Y coordinate of last touch

## Examples

The library includes three example sketches:

1. **BasicExample** - Shows basic initialization, drawing shapes, printing text, and touch input
2. **ShapesExample** - Demonstrates all available drawing functions
3. **TouchExample** - Shows how to read and respond to touch input

## Hardware Requirements

- E-Blocks 3 Graphical Touchscreen Display
- Arduino Mega 2560 or ESP32S3
- Serial connection between Arduino and display (115200 baud default)

## UART Channel Selection

**IMPORTANT:** Different boards use different UART channels:

- **Arduino Mega 2560**: Use **Serial3** (UART channel 3)
  - Display TX → Arduino pin 14 (RX3)
  - Display RX → Arduino pin 15 (TX3)
  
- **ESP32S3**: Use **Serial2** (UART channel 2)
  - You can choose any GPIO pins for Serial2
  - Example: Display TX → ESP32S3 pin 18, Display RX → ESP32S3 pin 17
  - Configure pins when calling `Serial2.begin()`

The library constructor accepts any `HardwareSerial` object, so you can use any available UART on your board.

## Notes

- The library uses HardwareSerial for communication
- Default baud rate is 115200
- All coordinates are in pixels
- Colors are RGB values from 0-255
- The display must be connected to the Serial port before calling `begin()`
- **For ESP32S3**: You must call `Serial2.begin()` with pin configuration before calling `display.begin()`
- **For Arduino Mega**: The library will automatically configure Serial3 when you call `display.begin()`

## License

This library is provided as-is for use with E-Blocks 3 displays.

