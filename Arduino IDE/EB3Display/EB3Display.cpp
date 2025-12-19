/*
  EB3Display.cpp - Library implementation for E-Blocks 3 Graphical Touchscreen Display
  Compatible with Arduino Mega 2560 and ESP32S3
*/

#include "EB3Display.h"

// Constructor
EB3Display::EB3Display(HardwareSerial& serialPort, unsigned long baudRate) {
  _serial = &serialPort;
  _baudRate = baudRate;
  _txCount = 0;
  _rxCount = 0;
  _rxBufferIndex = 0;
  _touchX = -1;
  _touchY = -1;
  _timeout = 100; // 100ms timeout
}

// Initialize the display
void EB3Display::begin() {
  // Wait 2 seconds for display to be ready
  delay(2000);
  
  // Initialize serial communication
  _serial->begin(_baudRate);
  
  // Set default colors (black background, white foreground)
  setBackgroundColor(0, 0, 0);
  setForegroundColor(255, 255, 255);
  
  // Set default orientation (90 degrees clockwise)
  setDisplayOrientation(1);
  
  // Clear the display
  clearDisplay();
  
  // Set default font (if needed)
  // setExternalFont(0, "Ari14.bin", 1, 5);
}

// Clear the display
void EB3Display::clearDisplay() {
  _commandBuffer[0] = 'D';
  _txCount = 1;
  _rxCount = 0;
  sendCommand();
}

// Set display orientation
void EB3Display::setDisplayOrientation(uint8_t orientation) {
  _commandBuffer[0] = 'K';
  _commandBuffer[1] = orientation;
  _txCount = 2;
  _rxCount = 0;
  sendCommand();
}

// Set backlight brightness
void EB3Display::setBacklightBrightness(uint8_t brightness) {
  _commandBuffer[0] = 'J';
  _commandBuffer[1] = brightness;
  _txCount = 2;
  _rxCount = 0;
  sendCommand();
}

// Set foreground color
void EB3Display::setForegroundColor(uint8_t red, uint8_t green, uint8_t blue) {
  _commandBuffer[0] = 'B';
  _commandBuffer[1] = red;
  _commandBuffer[2] = green;
  _commandBuffer[3] = blue;
  _txCount = 4;
  _rxCount = 0;
  sendCommand();
}

// Set background color
void EB3Display::setBackgroundColor(uint8_t red, uint8_t green, uint8_t blue) {
  _commandBuffer[0] = 'C';
  _commandBuffer[1] = red;
  _commandBuffer[2] = green;
  _commandBuffer[3] = blue;
  _txCount = 4;
  _rxCount = 0;
  sendCommand();
}

// Draw a pixel
void EB3Display::drawPixel(uint16_t x, uint16_t y) {
  _commandBuffer[0] = 'z';
  _commandBuffer[1] = x & 0xFF;
  _commandBuffer[2] = (x >> 8) & 0xFF;
  _commandBuffer[3] = y & 0xFF;
  _commandBuffer[4] = (y >> 8) & 0xFF;
  _txCount = 5;
  _rxCount = 0;
  sendCommand();
}

// Draw a line
void EB3Display::drawLine(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2) {
  _commandBuffer[0] = 'E';
  _commandBuffer[1] = x1 & 0xFF;
  _commandBuffer[2] = (x1 >> 8) & 0xFF;
  _commandBuffer[3] = y1 & 0xFF;
  _commandBuffer[4] = (y1 >> 8) & 0xFF;
  _commandBuffer[5] = x2 & 0xFF;
  _commandBuffer[6] = (x2 >> 8) & 0xFF;
  _commandBuffer[7] = y2 & 0xFF;
  _commandBuffer[8] = (y2 >> 8) & 0xFF;
  _txCount = 9;
  _rxCount = 0;
  sendCommand();
}

// Draw a rectangle
void EB3Display::drawRectangle(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, bool transparent, bool solid) {
  uint16_t width = x2 - x1;
  uint16_t height = y2 - y1;
  
  _commandBuffer[0] = 'F';
  _commandBuffer[1] = x1 & 0xFF;
  _commandBuffer[2] = (x1 >> 8) & 0xFF;
  _commandBuffer[3] = y1 & 0xFF;
  _commandBuffer[4] = (y1 >> 8) & 0xFF;
  _commandBuffer[5] = width & 0xFF;
  _commandBuffer[6] = (width >> 8) & 0xFF;
  _commandBuffer[7] = height & 0xFF;
  _commandBuffer[8] = (height >> 8) & 0xFF;
  _commandBuffer[9] = transparent ? 1 : 0;
  _commandBuffer[10] = solid ? 1 : 0;
  _txCount = 11;
  _rxCount = 0;
  sendCommand();
}

// Draw a rounded rectangle
void EB3Display::drawRoundedRectangle(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t radius, bool transparent, bool solid) {
  uint16_t width = x2 - x1;
  uint16_t height = y2 - y1;
  
  _commandBuffer[0] = 't';
  _commandBuffer[1] = x1 & 0xFF;
  _commandBuffer[2] = (x1 >> 8) & 0xFF;
  _commandBuffer[3] = y1 & 0xFF;
  _commandBuffer[4] = (y1 >> 8) & 0xFF;
  _commandBuffer[5] = width & 0xFF;
  _commandBuffer[6] = (width >> 8) & 0xFF;
  _commandBuffer[7] = height & 0xFF;
  _commandBuffer[8] = (height >> 8) & 0xFF;
  _commandBuffer[9] = radius & 0xFF;
  _commandBuffer[10] = (radius >> 8) & 0xFF;
  _commandBuffer[11] = transparent ? 1 : 0;
  _commandBuffer[12] = solid ? 1 : 0;
  _txCount = 13;
  _rxCount = 0;
  sendCommand();
}

// Draw a circle
void EB3Display::drawCircle(uint16_t x, uint16_t y, uint16_t radius, bool transparent, bool solid) {
  // Adjust coordinates for center-based drawing
  uint16_t xPos = x - radius;
  uint16_t yPos = y - radius;
  uint16_t diameter = radius * 2;
  
  _commandBuffer[0] = 'y';
  _commandBuffer[1] = xPos & 0xFF;
  _commandBuffer[2] = (xPos >> 8) & 0xFF;
  _commandBuffer[3] = yPos & 0xFF;
  _commandBuffer[4] = (yPos >> 8) & 0xFF;
  _commandBuffer[5] = diameter & 0xFF;
  _commandBuffer[6] = (diameter >> 8) & 0xFF;
  _commandBuffer[7] = diameter & 0xFF;
  _commandBuffer[8] = (diameter >> 8) & 0xFF;
  _commandBuffer[9] = transparent ? 1 : 0;
  _commandBuffer[10] = solid ? 1 : 0;
  _txCount = 11;
  _rxCount = 0;
  sendCommand();
}

// Draw an ellipse
void EB3Display::drawEllipse(uint16_t x, uint16_t y, uint16_t xRadius, uint16_t yRadius, bool transparent, bool solid) {
  // Adjust coordinates for center-based drawing
  uint16_t xPos = x - xRadius;
  uint16_t yPos = y - yRadius;
  uint16_t xDiameter = xRadius * 2;
  uint16_t yDiameter = yRadius * 2;
  
  _commandBuffer[0] = 'y';
  _commandBuffer[1] = xPos & 0xFF;
  _commandBuffer[2] = (xPos >> 8) & 0xFF;
  _commandBuffer[3] = yPos & 0xFF;
  _commandBuffer[4] = (yPos >> 8) & 0xFF;
  _commandBuffer[5] = xDiameter & 0xFF;
  _commandBuffer[6] = (xDiameter >> 8) & 0xFF;
  _commandBuffer[7] = yDiameter & 0xFF;
  _commandBuffer[8] = (yDiameter >> 8) & 0xFF;
  _commandBuffer[9] = transparent ? 1 : 0;
  _commandBuffer[10] = solid ? 1 : 0;
  _txCount = 11;
  _rxCount = 0;
  sendCommand();
}

// Draw an arc
void EB3Display::drawArc(uint16_t x, uint16_t y, uint16_t radius, uint16_t startAngle, uint16_t endAngle, uint16_t resolution, bool transparent, bool solid) {
  _commandBuffer[0] = 's';
  _commandBuffer[1] = x & 0xFF;
  _commandBuffer[2] = (x >> 8) & 0xFF;
  _commandBuffer[3] = y & 0xFF;
  _commandBuffer[4] = (y >> 8) & 0xFF;
  _commandBuffer[5] = radius & 0xFF;
  _commandBuffer[6] = (radius >> 8) & 0xFF;
  _commandBuffer[7] = startAngle & 0xFF;
  _commandBuffer[8] = (startAngle >> 8) & 0xFF;
  _commandBuffer[9] = endAngle & 0xFF;
  _commandBuffer[10] = (endAngle >> 8) & 0xFF;
  _commandBuffer[11] = resolution & 0xFF;
  _commandBuffer[12] = (resolution >> 8) & 0xFF;
  _commandBuffer[13] = transparent ? 1 : 0;
  _commandBuffer[14] = solid ? 1 : 0;
  _txCount = 15;
  _rxCount = 0;
  sendCommand();
}

// Print text
void EB3Display::printText(const char* text, uint16_t x, uint16_t y, uint8_t font, bool transparent) {
  _commandBuffer[0] = 'G';
  _commandBuffer[1] = x & 0xFF;
  _commandBuffer[2] = (x >> 8) & 0xFF;
  _commandBuffer[3] = y & 0xFF;
  _commandBuffer[4] = (y >> 8) & 0xFF;
  _commandBuffer[5] = font;
  _commandBuffer[6] = transparent ? 1 : 0;
  _commandBuffer[7] = 0;
  _txCount = 8;
  _rxCount = 0;
  sendCommandWithString(text);
}

// Print number
void EB3Display::printNumber(int16_t number, uint16_t x, uint16_t y, uint8_t font, bool transparent) {
  char temp[20];
  sprintf(temp, "%d", number);
  printText(temp, x, y, font, transparent);
}

// Print float
void EB3Display::printFloat(float number, uint8_t decimalPlaces, uint16_t x, uint16_t y, uint8_t font, bool transparent) {
  char temp[20];
  dtostrf(number, 0, decimalPlaces, temp);
  printText(temp, x, y, font, transparent);
}

// Check if screen was touched
bool EB3Display::touchCheck() {
  _commandBuffer[0] = 'O';
  _txCount = 1;
  _rxCount = 4;  // We expect 4 bytes back (X low, X high, Y low, Y high)
  _rxBufferIndex = 0;  // Reset buffer index
  
  sendCommand();
  
  // Read the touch coordinates from the receive buffer
  if (_rxBufferIndex >= 4) {
    _touchX = _rxBuffer[0] | (_rxBuffer[1] << 8);
    _touchY = _rxBuffer[2] | (_rxBuffer[3] << 8);
    
    // Check if coordinates are valid (not -1 or invalid)
    if (_touchX >= 0 && _touchY >= 0 && _touchX < 800 && _touchY < 480) {
      return true;
    } else {
      _touchX = -1;
      _touchY = -1;
      return false;
    }
  } else {
    // Didn't receive enough data
    _touchX = -1;
    _touchY = -1;
    return false;
  }
}

// Get X coordinate of last touch
uint16_t EB3Display::touchReadX() {
  if (_touchX >= 0) {
    return (uint16_t)_touchX;
  }
  return 0;
}

// Get Y coordinate of last touch
uint16_t EB3Display::touchReadY() {
  if (_touchY >= 0) {
    return (uint16_t)_touchY;
  }
  return 0;
}

// Set external font
void EB3Display::setExternalFont(uint8_t font, const char* filename, uint8_t characterSpacing, uint8_t spaceWidth) {
  _commandBuffer[0] = '+';
  _commandBuffer[1] = font;
  _commandBuffer[2] = characterSpacing;
  _commandBuffer[3] = spaceWidth;
  _txCount = 4;
  _rxCount = 0;
  sendCommandWithString(filename);
}

// Set font scaler
void EB3Display::setFontScaler(uint8_t scaleX, uint8_t scaleY) {
  _commandBuffer[0] = '6';
  _commandBuffer[1] = scaleX;
  _commandBuffer[2] = scaleY;
  _txCount = 3;
  _rxCount = 0;
  sendCommand();
}

// Draw bitmap
uint8_t EB3Display::drawBitmap(const char* filename, uint16_t x, uint16_t y, uint8_t orientation, bool transparency, uint8_t flip) {
  _commandBuffer[0] = 'R';
  _commandBuffer[1] = x & 0xFF;
  _commandBuffer[2] = (x >> 8) & 0xFF;
  _commandBuffer[3] = y & 0xFF;
  _commandBuffer[4] = (y >> 8) & 0xFF;
  _commandBuffer[5] = orientation;
  _commandBuffer[6] = transparency ? 1 : 0;
  _commandBuffer[7] = flip;
  _txCount = 8;
  _rxCount = 0;
  sendCommandWithString(filename);
  
  return receiveByte();
}

// Draw scaled bitmap
uint8_t EB3Display::drawBitmapScaled(const char* filename, uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint8_t orientation, bool transparency, uint8_t flip) {
  _commandBuffer[0] = '9';
  _commandBuffer[1] = x & 0xFF;
  _commandBuffer[2] = (x >> 8) & 0xFF;
  _commandBuffer[3] = y & 0xFF;
  _commandBuffer[4] = (y >> 8) & 0xFF;
  _commandBuffer[5] = width & 0xFF;
  _commandBuffer[6] = (width >> 8) & 0xFF;
  _commandBuffer[7] = height & 0xFF;
  _commandBuffer[8] = (height >> 8) & 0xFF;
  _commandBuffer[9] = orientation;
  _commandBuffer[10] = transparency ? 1 : 0;
  _commandBuffer[11] = flip;
  _txCount = 12;
  _rxCount = 0;
  sendCommandWithString(filename);
  
  return receiveByte();
}

// Set bitmap transparency color
void EB3Display::setBitmapTransparency(uint8_t red, uint8_t green, uint8_t blue) {
  _commandBuffer[0] = 'S';
  _commandBuffer[1] = red;
  _commandBuffer[2] = green;
  _commandBuffer[3] = blue;
  _txCount = 4;
  _rxCount = 0;
  sendCommand();
}

// Draw QR code
void EB3Display::drawQRCode(uint16_t x, uint16_t y, uint8_t scaler, const char* text) {
  _commandBuffer[0] = '5';
  _commandBuffer[1] = x & 0xFF;
  _commandBuffer[2] = (x >> 8) & 0xFF;
  _commandBuffer[3] = y & 0xFF;
  _commandBuffer[4] = (y >> 8) & 0xFF;
  _commandBuffer[5] = scaler;
  _txCount = 6;
  _rxCount = 0;
  sendCommandWithString(text);
}

// Send command packet
void EB3Display::sendCommand() {
  sendByte(':');
  
  for (uint8_t i = 0; i < _txCount; i++) {
    sendByte(_commandBuffer[i]);
  }
  
  sendByte(';');
  sendByte('\n');
  
  receiveReply();
}

// Send command with string
void EB3Display::sendCommandWithString(const char* str) {
  sendByte(':');
  
  for (uint8_t i = 0; i < _txCount; i++) {
    sendByte(_commandBuffer[i]);
  }
  
  // Send the string
  uint8_t idx = 0;
  while (str[idx] != 0) {
    sendByte(str[idx]);
    idx++;
  }
  
  sendByte(0); // Null terminator
  sendByte(';');
  sendByte('\n');
  
  receiveReply();
}

// Send command with array
void EB3Display::sendCommandWithArray(uint8_t* data, uint16_t count) {
  sendByte(':');
  
  for (uint8_t i = 0; i < _txCount; i++) {
    sendByte(_commandBuffer[i]);
  }
  
  // Send the array
  for (uint16_t i = 0; i < count; i++) {
    sendByte(data[i]);
  }
  
  sendByte(';');
  sendByte('\n');
  
  receiveReply();
}

// Receive reply from display
uint8_t EB3Display::receiveReply() {
  uint8_t retry = 50;
  uint8_t rxDone = 0;
  uint8_t rxMode = 0;
  uint8_t byteCount = 0;
  _rxBufferIndex = 0;  // Reset buffer index
  
  while (rxDone == 0) {
    uint8_t rxByte = receiveByte();
    
    if (rxByte == 255) {
      // Timeout
      if (retry == 0) {
        rxDone = 1;
      } else {
        retry--;
      }
    } else {
      if (rxMode == 0) {
        // Looking for ':'
        if (rxByte == ':') {
          rxMode = 1;
        }
      } else if (rxMode == 1) {
        // Looking for command echo
        if (rxByte == _commandBuffer[0]) {
          rxMode = 2;
        } else {
          rxMode = 0;
        }
      } else {
        // Reading data
        // Check for end marker ";\n"
        if (rxByte == ';') {
          uint8_t nextByte = receiveByte();
          if (nextByte == '\n') {
            rxDone = 1;
          } else {
            // If we got ';' but not '\n', store ';' if we need more data
            // (This shouldn't normally happen, but handle it)
            if (_rxCount > 0 && _rxBufferIndex < _rxCount && _rxBufferIndex < sizeof(_rxBuffer)) {
              _rxBuffer[_rxBufferIndex++] = rxByte;
              byteCount++;
            }
            if (nextByte != 255 && _rxCount > 0 && _rxBufferIndex < _rxCount && _rxBufferIndex < sizeof(_rxBuffer)) {
              _rxBuffer[_rxBufferIndex++] = nextByte;
              byteCount++;
            }
          }
        } else {
          // Store data byte if we're expecting data
          // Only store up to _rxCount bytes
          if (_rxCount > 0 && _rxBufferIndex < _rxCount && _rxBufferIndex < sizeof(_rxBuffer)) {
            _rxBuffer[_rxBufferIndex++] = rxByte;
            byteCount++;
          }
        }
      }
    }
  }
  
  return byteCount;
}

// Send a byte
void EB3Display::sendByte(uint8_t byte) {
  _serial->write(byte);
}

// Receive a byte with timeout
uint8_t EB3Display::receiveByte() {
  unsigned long startTime = millis();
  
  while ((millis() - startTime) < _timeout) {
    if (_serial->available() > 0) {
      return _serial->read();
    }
  }
  
  return 255; // Timeout indicator
}

