/*
  EB3Display.h - Library for controlling E-Blocks 3 Graphical Touchscreen Display
  Compatible with Arduino Mega 2560 and ESP32S3
  Created for simple serial communication with the display
*/

#ifndef EB3Display_h
#define EB3Display_h

#include "Arduino.h"

// Library version
#define EB3DISPLAY_VERSION "1.0.0"

class EB3Display {
  public:
    // Constructor - specify Serial port and baud rate (default 115200)
    EB3Display(HardwareSerial& serialPort = Serial, unsigned long baudRate = 115200);
    
    // Initialize the display - must be called first
    void begin();
    
    // Display control functions
    void clearDisplay();
    void setDisplayOrientation(uint8_t orientation); // 0=Default, 1=90°CW, 2=180°, 3=270°CW
    void setBacklightBrightness(uint8_t brightness); // 0-255, 0=Off, 255=Max
    
    // Color functions
    void setForegroundColor(uint8_t red, uint8_t green, uint8_t blue);
    void setBackgroundColor(uint8_t red, uint8_t green, uint8_t blue);
    
    // Drawing functions - basic shapes
    void drawPixel(uint16_t x, uint16_t y);
    void drawLine(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2);
    void drawRectangle(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, bool transparent, bool solid);
    void drawRoundedRectangle(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t radius, bool transparent, bool solid);
    void drawCircle(uint16_t x, uint16_t y, uint16_t radius, bool transparent, bool solid);
    void drawEllipse(uint16_t x, uint16_t y, uint16_t xRadius, uint16_t yRadius, bool transparent, bool solid);
    void drawArc(uint16_t x, uint16_t y, uint16_t radius, uint16_t startAngle, uint16_t endAngle, uint16_t resolution, bool transparent, bool solid);
    
    // Text functions
    void printText(const char* text, uint16_t x, uint16_t y, uint8_t font = 0, bool transparent = false);
    void printNumber(int16_t number, uint16_t x, uint16_t y, uint8_t font = 0, bool transparent = false);
    void printFloat(float number, uint8_t decimalPlaces, uint16_t x, uint16_t y, uint8_t font = 0, bool transparent = false);
    
    // Touch screen functions
    bool touchCheck(); // Returns true if screen was touched
    uint16_t touchReadX(); // Get X coordinate of last touch
    uint16_t touchReadY(); // Get Y coordinate of last touch
    
    // Font functions
    void setExternalFont(uint8_t font, const char* filename, uint8_t characterSpacing, uint8_t spaceWidth);
    void setFontScaler(uint8_t scaleX, uint8_t scaleY);
    
    // Bitmap functions
    uint8_t drawBitmap(const char* filename, uint16_t x, uint16_t y, uint8_t orientation = 0, bool transparency = false, uint8_t flip = 0);
    uint8_t drawBitmapScaled(const char* filename, uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint8_t orientation = 0, bool transparency = false, uint8_t flip = 0);
    void setBitmapTransparency(uint8_t red, uint8_t green, uint8_t blue);
    
    // QR Code function
    void drawQRCode(uint16_t x, uint16_t y, uint8_t scaler, const char* text);
    
  private:
    HardwareSerial* _serial;
    unsigned long _baudRate;
    uint8_t _commandBuffer[20];
    uint8_t _rxBuffer[32];  // Buffer for receiving data
    uint8_t _txCount;
    uint8_t _rxCount;
    uint8_t _rxBufferIndex;  // Index for storing received data
    int16_t _touchX;
    int16_t _touchY;
    uint8_t _timeout;
    
    // Internal communication functions
    void sendCommand();
    void sendCommandWithString(const char* str);
    void sendCommandWithArray(uint8_t* data, uint16_t count);
    uint8_t receiveReply();
    void sendByte(uint8_t byte);
    uint8_t receiveByte();
};

#endif

