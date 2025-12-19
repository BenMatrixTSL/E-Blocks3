/*
  EB3Display.h - Header file for E-Blocks 3 Display Library
  Device: PIC18F67K40
  Uses standard PIC UART (no Flowcode dependencies)
*/

#ifndef EB3DISPLAY_H
#define EB3DISPLAY_H

#include <xc.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

// Clock speed (64 MHz)
#define CLOCK_SPEED 64000000UL

// UART Configuration (UART2 for display)
#define UART_BAUD_RATE 115200UL
#define UART_TX_PIN 0  // RG0
#define UART_RX_PIN 1  // RG1

// Circular buffer for UART receive
#define RX_BUFFER_SIZE 32

// Display command buffer size
#define COMMAND_BUFFER_SIZE 20

// Type definitions (using standard C types)
typedef uint8_t  uint8;
typedef uint16_t uint16;
typedef uint32_t uint32;
typedef int16_t  int16;
typedef int32_t  int32;
typedef float    float32;
typedef char     char8;
typedef bool     bool8;

// Circular buffer structure
typedef struct {
    uint8 data[RX_BUFFER_SIZE];
    uint16 start;
    uint16 end;
    uint8 lookForCounter;
} CircularBuffer;

// Display command structure
typedef struct {
    uint8 commandTx[COMMAND_BUFFER_SIZE];
    uint8 txCount;
    uint8 rxCount;
    uint16 backgroundColor;
    uint16 foregroundColor;
    int16 touchCoords[2];
    bool simTouched;
} DisplayState;

// Circular buffer functions
void RXCB_FlushBuffer(void);
uint16 RXCB_GetByte(void);
uint8 RXCB_PutByte(uint8 data);
uint16 RXCB_GetNumberBytes(void);
uint8 RXCB_LookForValue(const char* value, uint8 numChars, uint8 removeContent, uint8 resetFind);
void RXCB_GetArray(uint8* data, uint16 numBytes);
void RXCB_GetString(char* retval, uint16 maxLength);
void RXCB_PutString(const char* data);

// UART functions (using PIC UART2)
void UART2_Init(void);
void UART2_SendByte(uint8 byte);
uint16 UART2_ReceiveByte(uint8 timeout);
void UART2_SendString(const char* data);
void UART2_SendByteArray(const uint8* data, uint16 numBytes);

// Delay functions
void DelayMs(uint16 ms);
void DelayS(uint8 seconds);

// Utility functions
uint16 StringLength(const char* str);
void NumberToString(int32 number, char* buffer, uint8 bufferSize);
void FloatToString(float32 number, uint8 numDecimals, char* buffer, uint8 bufferSize);

// Display functions
void Display_Initialise(void);
void Display_ClearDisplay(void);
void Display_SetForegroundColour(uint8 red, uint8 green, uint8 blue);
void Display_SetBackgroundColour(uint8 red, uint8 green, uint8 blue);
void Display_SetDisplayOrientation(uint8 orientation);
void Display_BacklightBrightness(uint8 brightness);
void Display_DrawRectangle(uint16 x1, uint16 y1, uint16 x2, uint16 y2, uint8 transparent, uint8 solid);
void Display_DrawRoundedRectangle(uint16 x1, uint16 y1, uint16 x2, uint16 y2, uint16 radius, uint8 transparent, uint8 solid);
void Display_DrawCircle(uint16 x, uint16 y, uint16 radius, uint8 transparent, uint8 solid);
void Display_DrawEllipse(uint16 x, uint16 y, uint16 xRadius, uint16 yRadius, uint8 transparent, uint8 solid);
void Display_DrawLine(uint16 x1, uint16 y1, uint16 x2, uint16 y2);
void Display_DrawArc(uint16 x, uint16 y, uint16 radius, uint16 startAngle, uint16 endAngle, uint16 resolution, uint8 transparent, uint8 solid);
void Display_Plot(uint16 x, uint16 y);
void Display_Print(const char* str, uint16 x, uint16 y, uint8 font, uint8 transparent);
void Display_PrintNumber(int16 number, uint16 x, uint16 y, uint8 font, uint8 transparent);
void Display_PrintFloat(float32 number, uint8 numDecimals, uint16 x, uint16 y, uint8 font, uint8 transparent);
bool Display_TouchCheck(void);
uint16 Display_TouchReadCoord(uint8 axis);
uint8 Display_SendCommand(void);
uint8 Display_SendCommandWithString(const char* str);
uint8 Display_SendCommandWithArray(const uint8* data, uint16 count);
uint8 Display_ReceiveReply(void);

// Font functions (simplified - using embedded font data)
uint8 Font_ReadWidth(uint8 character);
uint8 Font_ReadFontStat(uint8 index);

// External variables
extern CircularBuffer rxBuffer;
extern DisplayState displayState;

#endif // EB3DISPLAY_H

