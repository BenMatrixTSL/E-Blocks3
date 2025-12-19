/*
  EB3Display.c - Implementation file for E-Blocks 3 Display Library
  Device: PIC18F67K40
  Uses standard PIC UART (no Flowcode dependencies)
*/

#include "EB3Display.h"

// Global variables
CircularBuffer rxBuffer;
DisplayState displayState;

// Font data (simplified - embedded ASCII font)
// Width data for characters (space to ~)
const uint8 fontWidths[] = {
    5, 3, 8, 7, 10, 8, 1, 3, 3, 5, 7, 1, 4, 1, 4, 6, 3, 6, 6, 7, 6, 6, 6, 6, 6, 1, 1, 6, 6, 6, 6, 13,
    9, 7, 8, 8, 7, 7, 9, 7, 1, 5, 8, 7, 9, 7, 9, 7, 9, 8, 7, 7, 7, 9, 13, 8, 9, 8, 2, 4, 2, 5, 8, 2,
    6, 6, 5, 6, 6, 4, 6, 6, 1, 2, 6, 1, 9, 6, 6, 6, 6, 4, 5, 4, 6, 7, 9, 6, 7, 6, 3, 1, 3, 7, 7
};

#define FONT_HEIGHT 14
#define FONT_SPACE_WIDTH 5

//=============================================================================
// Circular Buffer Functions
//=============================================================================

void RXCB_FlushBuffer(void)
{
    rxBuffer.start = 0;
    rxBuffer.end = 0;
    rxBuffer.lookForCounter = 0;
}

uint16 RXCB_GetByte(void)
{
    uint16 retval = 256;
    
    if (rxBuffer.start != rxBuffer.end)
    {
        retval = rxBuffer.data[rxBuffer.start];
        rxBuffer.start = (rxBuffer.start + 1) % RX_BUFFER_SIZE;
    }
    
    return retval;
}

uint8 RXCB_PutByte(uint8 data)
{
    uint16 temp = (rxBuffer.end + 1) % RX_BUFFER_SIZE;
    
    if (temp != rxBuffer.start)
    {
        rxBuffer.data[rxBuffer.end] = data;
        rxBuffer.end = temp;
        return 1;
    }
    
    return 0;
}

uint16 RXCB_GetNumberBytes(void)
{
    if (rxBuffer.end >= rxBuffer.start)
    {
        return rxBuffer.end - rxBuffer.start;
    }
    else
    {
        return (RX_BUFFER_SIZE - rxBuffer.start) + rxBuffer.end;
    }
}

uint8 RXCB_LookForValue(const char* value, uint8 numChars, uint8 removeContent, uint8 resetFind)
{
    uint8 retval = 0;
    uint8 comparedata;
    uint16 numBytes;
    uint16 dataIndex;
    uint16 searchIndex;
    
    if (resetFind == 1)
    {
        rxBuffer.lookForCounter = 0;
    }
    
    searchIndex = rxBuffer.lookForCounter;
    numBytes = RXCB_GetNumberBytes();
    
    while (numChars > rxBuffer.lookForCounter)
    {
        if (numBytes > 0)
        {
            if (removeContent == 1)
            {
                comparedata = RXCB_GetByte();
            }
            else
            {
                dataIndex = (rxBuffer.start + searchIndex) % RX_BUFFER_SIZE;
                comparedata = rxBuffer.data[dataIndex];
                searchIndex = searchIndex + 1;
            }
            
            if (comparedata == value[rxBuffer.lookForCounter])
            {
                rxBuffer.lookForCounter = rxBuffer.lookForCounter + 1;
                
                if (rxBuffer.lookForCounter == numChars)
                {
                    rxBuffer.lookForCounter = 0;
                    numChars = 0;
                    retval = 1;
                }
            }
            else
            {
                if (rxBuffer.lookForCounter > 0)
                {
                    rxBuffer.lookForCounter = 0;
                    if (comparedata == value[rxBuffer.lookForCounter])
                    {
                        rxBuffer.lookForCounter = rxBuffer.lookForCounter + 1;
                    }
                }
            }
            
            numBytes = numBytes - 1;
        }
        else
        {
            numChars = 0;
        }
    }
    
    return retval;
}

void RXCB_GetArray(uint8* data, uint16 numBytes)
{
    uint16 idx = 0;
    
    while (idx < numBytes)
    {
        data[idx] = RXCB_GetByte();
        idx = idx + 1;
    }
}

void RXCB_GetString(char* retval, uint16 maxLength)
{
    uint16 idx = 0;
    
    if (maxLength > 1)
    {
        maxLength = maxLength - 1;
    }
    
    while (idx < maxLength)
    {
        retval[idx] = RXCB_GetByte();
        
        if ((retval[idx] == 0) || (retval[idx] == 255))
        {
            break;
        }
        else
        {
            idx = idx + 1;
        }
    }
    
    retval[idx] = 0;
}

void RXCB_PutString(const char* data)
{
    uint16 idx = 0;
    uint16 len = StringLength(data);
    
    while (idx < len)
    {
        RXCB_PutByte(data[idx]);
        idx = idx + 1;
    }
}

//=============================================================================
// UART Functions (PIC UART2)
//=============================================================================

void UART2_Init(void)
{
    // Configure UART2 for 115200 baud at 64 MHz
    // Follow Flowcode initialization order for PIC18F67K40
    
    // Set TX and RX pins (RG0 = TX, RG1 = RX)
    TRISGbits.TRISG0 = 0;  // TX output
    TRISGbits.TRISG1 = 1;  // RX input
    
    // Step 1: Set BRGH first (Flowcode order)
    TX2STAbits.BRGH = 1;   // High speed baud rate
    
    // Step 2: Clear BAUD2CON register (Flowcode sets it to 0)
    BAUD2CON = 0;          // Clear entire register
    
    // Step 3: Calculate and set baud rate (Flowcode formula)
    // Formula: SPBRG2 = (((FOSC / BaudRate) - 8) / 16)
    // SPBRG2 = (((64000000 / 115200) - 8) / 16)
    // SPBRG2 = ((555.56 - 8) / 16) = 34.22 ≈ 34
    SPBRG2 = 34;           // Baud rate generator value
    
    // Step 4: Clear RC2STA register (Flowcode sets it to 0 first)
    RC2STA = 0;           // Clear entire register
    
    // Step 5: Enable serial port (SPEN must be set before CREN)
    RC2STAbits.SPEN = 1;   // Serial port enable
    
    // Step 6: Enable transmitter
    TX2STAbits.TXEN = 1;   // Enable transmitter
    
    // Step 7: Enable continuous receive
    RC2STAbits.CREN = 1;   // Continuous receive enable
    
    // Clear any pending interrupts
    PIR3bits.RC2IF = 0;    // Clear receive interrupt flag
    PIR3bits.TX2IF = 0;    // Clear transmit interrupt flag
    
    // Enable UART2 receive interrupt (for circular buffer method)
    PIE3bits.RC2IE = 1;    // Enable UART2 receive interrupt
    INTCONbits.PEIE = 1;   // Enable peripheral interrupts
    INTCONbits.GIE = 1;    // Enable global interrupts
}

void UART2_SendByte(uint8 byte)
{
    // Wait until transmitter is ready (TRMT = 1 means transmit shift register is empty)
    while (!TX2STAbits.TRMT);
    
    // Send the byte
    TX2REG = byte;
}

uint16 UART2_ReceiveByte(uint8 timeout)
{
    uint16 counter = 0;
    uint16 byteFromBuffer;
    
    // With interrupts enabled, the interrupt handler puts data in the circular buffer
    // So we read from the buffer, not directly from the UART register
    
    // First, check if data is already available in the circular buffer
    byteFromBuffer = RXCB_GetByte();
    if (byteFromBuffer <= 255)
    {
        // Data available in buffer, return it immediately
        return byteFromBuffer;
    }
    
    // No data in buffer yet - wait for interrupt handler to fill it
    // Check for overrun error - if set, clear it
    if (RC2STAbits.OERR)
    {
        RC2STAbits.CREN = 0;  // Disable receive
        RC2STAbits.CREN = 1;  // Re-enable receive to clear OERR
    }
    
    // Wait for data to arrive (interrupt handler will put it in buffer)
    while (counter < timeout)
    {
        // Check buffer again (interrupt might have filled it)
        byteFromBuffer = RXCB_GetByte();
        if (byteFromBuffer <= 255)
        {
            // Got data from buffer
            return byteFromBuffer;
        }
        
        // Small delay to avoid tight loop (interrupt will fire when data arrives)
        DelayMs(1);
        counter = counter + 1;
    }
    
    // Timeout - no data received
    return 256;  // Timeout indicator
}

void UART2_SendString(const char* data)
{
    uint16 idx = 0;
    uint16 len = StringLength(data);
    
    while (idx < len)
    {
        UART2_SendByte(data[idx]);
        idx = idx + 1;
    }
}

void UART2_SendByteArray(const uint8* data, uint16 numBytes)
{
    uint16 idx = 0;
    
    while (idx < numBytes)
    {
        UART2_SendByte(data[idx]);
        idx = idx + 1;
    }
}

//=============================================================================
// Delay Functions
//=============================================================================

#define _XTAL_FREQ 64000000

void DelayMs(uint16 ms)
{
	while (ms--)
	{
		__delay_ms(1);
	}
}

void DelayS(uint8 seconds)
{
    uint16 i;
    
    for (i = 0; i < seconds; i++)
    {
        DelayMs(1000);
    }
}

//=============================================================================
// Utility Functions
//=============================================================================

uint16 StringLength(const char* str)
{
    uint16 len = 0;
    
    while (str[len] != 0)
    {
        len = len + 1;
    }
    
    return len;
}

void NumberToString(int32 number, char* buffer, uint8 bufferSize)
{
    // Simple integer to string conversion
    uint8 idx = 0;
    uint8 negative = 0;
    int32 temp;
    char tempBuffer[12];
    uint8 i;
    
    if (number < 0)
    {
        negative = 1;
        number = -number;
    }
    
    if (number == 0)
    {
        buffer[0] = '0';
        buffer[1] = 0;
        return;
    }
    
    temp = number;
    idx = 0;
    
    while (temp > 0 && idx < 11)
    {
        tempBuffer[idx] = '0' + (temp % 10);
        temp = temp / 10;
        idx = idx + 1;
    }
    
    i = 0;
    if (negative && i < (bufferSize - 1))
    {
        buffer[i] = '-';
        i = i + 1;
    }
    
    while (idx > 0 && i < (bufferSize - 1))
    {
        idx = idx - 1;
        buffer[i] = tempBuffer[idx];
        i = i + 1;
    }
    
    buffer[i] = 0;
}

void FloatToString(float32 number, uint8 numDecimals, char* buffer, uint8 bufferSize)
{
    // Simple float to string conversion
    int32 intPart;
    int32 fracPart;
    uint8 i;
    
    if (number < 0)
    {
        buffer[0] = '-';
        number = -number;
        i = 1;
    }
    else
    {
        i = 0;
    }
    
    intPart = (int32)number;
    fracPart = (int32)((number - intPart) * 1000);  // 3 decimal places
    
    NumberToString(intPart, &buffer[i], bufferSize - i);
    i = StringLength(buffer);
    
    if (numDecimals > 0 && i < (bufferSize - 1))
    {
        buffer[i] = '.';
        i = i + 1;
        
        NumberToString(fracPart, &buffer[i], bufferSize - i);
    }
}

//=============================================================================
// Display Functions
//=============================================================================

uint8 Display_ReceiveReply(void)
{
    uint8 retry = 50;  // Match Flowcode retry count
    uint8 rxDone = 0;
    uint16 timeoutCounter = 0;
    uint16 totalBytes = 0;
    
    // Flush buffer first (like Flowcode)
    RXCB_FlushBuffer();
    
    // Reset LookForValue search counter
    RXCB_LookForValue("", 0, 0, 1);
    
    // Wait for response - interrupt handler is putting bytes in buffer automatically
    // We just need to look for the ";\n" pattern without removing or adding anything
    while (rxDone == 0)
    {
        // Check for end marker ";\n" in the buffer (without removing bytes)
        rxDone = RXCB_LookForValue(";\n", 2, 0, 0);
        
        if (rxDone)
        {
            RXCB_GetByte();
            RXCB_GetByte();
            
            // Found end marker - calculate data byte count
            // Buffer contains: ':' + command echo + data bytes + ';' + '\n'
            // So data bytes = totalBytes - 4 (for ':', command, ';', '\n')
            totalBytes = RXCB_GetNumberBytes();
            if (totalBytes >= 2)
            {
                return totalBytes - 2;  // Return count of data bytes
            }
            else
            {
                return 0;
            }
        }
        
        // No end marker yet - wait a bit
        DelayMs(1);
        timeoutCounter = timeoutCounter + 1;
        
        // Check timeout (100ms per retry)
        if (timeoutCounter >= 100)
        {
            timeoutCounter = 0;
            if (retry == 0)
            {
                // Timeout - no response received
                rxDone = 1;
            }
            else
            {
                retry = retry - 1;
            }
        }
    }
    
    // Timeout occurred - return 0
    return 0;
}

uint8 Display_SendCommand(void)
{
    uint8 retval;
    
    // Flush any old data first
    RXCB_FlushBuffer();
    
    // Send command packet: :<data>;\n
    UART2_SendByte(':');
    UART2_SendByteArray(displayState.commandTx, displayState.txCount);
    UART2_SendByte(';');
    UART2_SendByte('\n');
    
    retval = Display_ReceiveReply();
    
    return retval;
}

uint8 Display_SendCommandWithString(const char* str)
{
    uint8 retval;
    
    // Send command packet: :<data><string>\0;\n
    UART2_SendByte(':');
    UART2_SendByteArray(displayState.commandTx, displayState.txCount);
    UART2_SendString(str);
    UART2_SendByte('\0');
    UART2_SendByte(';');
    UART2_SendByte('\n');
    
    retval = Display_ReceiveReply();
    
    return retval;
}

uint8 Display_SendCommandWithArray(const uint8* data, uint16 count)
{
    uint8 retval;
    
    // Send command packet: :<data><array>;\n
    UART2_SendByte(':');
    UART2_SendByteArray(displayState.commandTx, displayState.txCount);
    UART2_SendByteArray(data, count);
    UART2_SendByte(';');
    UART2_SendByte('\n');
    
    retval = Display_ReceiveReply();
    
    return retval;
}

void Display_Initialise(void)
{
    uint8 idx;
    
    // Wait 2 seconds for display to be ready
    DelayS(2);
    
    // Initialize UART
    UART2_Init();
    
    // Initialize display state
    displayState.txCount = 0;
    displayState.rxCount = 0;
    displayState.touchCoords[0] = -1;
    displayState.touchCoords[1] = -1;
    displayState.simTouched = false;
    
    // Set default colors (black background, white foreground)
    Display_SetBackgroundColour(0, 0, 0);
    Display_SetForegroundColour(255, 255, 255);
    
    // Set default orientation (90 degrees clockwise)
    Display_SetDisplayOrientation(1);
    
    // Clear the display
    Display_ClearDisplay();
}

void Display_ClearDisplay(void)
{
    displayState.commandTx[0] = 'D';
    displayState.txCount = 1;
    displayState.rxCount = 0;
    
    Display_SendCommand();
}

void Display_SetForegroundColour(uint8 red, uint8 green, uint8 blue)
{
    displayState.commandTx[0] = 'B';
    displayState.commandTx[1] = red;
    displayState.commandTx[2] = green;
    displayState.commandTx[3] = blue;
    displayState.txCount = 4;
    displayState.rxCount = 0;
    
    Display_SendCommand();
}

void Display_SetBackgroundColour(uint8 red, uint8 green, uint8 blue)
{
    displayState.commandTx[0] = 'C';
    displayState.commandTx[1] = red;
    displayState.commandTx[2] = green;
    displayState.commandTx[3] = blue;
    displayState.txCount = 4;
    displayState.rxCount = 0;
    
    Display_SendCommand();
}

void Display_SetDisplayOrientation(uint8 orientation)
{
    displayState.commandTx[0] = 'K';
    displayState.commandTx[1] = orientation;
    displayState.txCount = 2;
    displayState.rxCount = 0;
    
    Display_SendCommand();
}

void Display_BacklightBrightness(uint8 brightness)
{
    displayState.commandTx[0] = 'J';
    displayState.commandTx[1] = brightness;
    displayState.txCount = 2;
    displayState.rxCount = 0;
    
    Display_SendCommand();
}

void Display_DrawRectangle(uint16 x1, uint16 y1, uint16 x2, uint16 y2, uint8 transparent, uint8 solid)
{
    uint16 width;
    uint16 height;
    
    width = x2 - x1;
    height = y2 - y1;
    
    displayState.commandTx[0] = 'F';
    displayState.commandTx[1] = x1;
    displayState.commandTx[2] = x1 >> 8;
    displayState.commandTx[3] = y1;
    displayState.commandTx[4] = y1 >> 8;
    displayState.commandTx[5] = width;
    displayState.commandTx[6] = width >> 8;
    displayState.commandTx[7] = height;
    displayState.commandTx[8] = height >> 8;
    displayState.commandTx[9] = transparent;
    displayState.commandTx[10] = solid;
    displayState.txCount = 11;
    displayState.rxCount = 0;
    
    Display_SendCommand();
}

void Display_DrawRoundedRectangle(uint16 x1, uint16 y1, uint16 x2, uint16 y2, uint16 radius, uint8 transparent, uint8 solid)
{
    uint16 width;
    uint16 height;
    
    width = x2 - x1;
    height = y2 - y1;
    
    displayState.commandTx[0] = 't';
    displayState.commandTx[1] = x1;
    displayState.commandTx[2] = x1 >> 8;
    displayState.commandTx[3] = y1;
    displayState.commandTx[4] = y1 >> 8;
    displayState.commandTx[5] = width;
    displayState.commandTx[6] = width >> 8;
    displayState.commandTx[7] = height;
    displayState.commandTx[8] = height >> 8;
    displayState.commandTx[9] = radius;
    displayState.commandTx[10] = radius >> 8;
    displayState.commandTx[11] = transparent;
    displayState.commandTx[12] = solid;
    displayState.txCount = 13;
    displayState.rxCount = 0;
    
    Display_SendCommand();
}

void Display_DrawCircle(uint16 x, uint16 y, uint16 radius, uint8 transparent, uint8 solid)
{
    x = x - radius;
    y = y - radius;
    radius = radius << 1;
    
    displayState.commandTx[0] = 'y';
    displayState.commandTx[1] = x;
    displayState.commandTx[2] = x >> 8;
    displayState.commandTx[3] = y;
    displayState.commandTx[4] = y >> 8;
    displayState.commandTx[5] = radius;
    displayState.commandTx[6] = radius >> 8;
    displayState.commandTx[7] = radius;
    displayState.commandTx[8] = radius >> 8;
    displayState.commandTx[9] = transparent;
    displayState.commandTx[10] = solid;
    displayState.txCount = 11;
    displayState.rxCount = 0;
    
    Display_SendCommand();
}

void Display_DrawEllipse(uint16 x, uint16 y, uint16 xRadius, uint16 yRadius, uint8 transparent, uint8 solid)
{
    x = x - xRadius;
    y = y - yRadius;
    xRadius = xRadius << 1;
    yRadius = yRadius << 1;
    
    displayState.commandTx[0] = 'y';
    displayState.commandTx[1] = x;
    displayState.commandTx[2] = x >> 8;
    displayState.commandTx[3] = y;
    displayState.commandTx[4] = y >> 8;
    displayState.commandTx[5] = xRadius;
    displayState.commandTx[6] = xRadius >> 8;
    displayState.commandTx[7] = yRadius;
    displayState.commandTx[8] = yRadius >> 8;
    displayState.commandTx[9] = transparent;
    displayState.commandTx[10] = solid;
    displayState.txCount = 11;
    displayState.rxCount = 0;
    
    Display_SendCommand();
}

void Display_DrawLine(uint16 x1, uint16 y1, uint16 x2, uint16 y2)
{
    displayState.commandTx[0] = 'E';
    displayState.commandTx[1] = x1;
    displayState.commandTx[2] = x1 >> 8;
    displayState.commandTx[3] = y1;
    displayState.commandTx[4] = y1 >> 8;
    displayState.commandTx[5] = x2;
    displayState.commandTx[6] = x2 >> 8;
    displayState.commandTx[7] = y2;
    displayState.commandTx[8] = y2 >> 8;
    displayState.txCount = 9;
    displayState.rxCount = 0;
    
    Display_SendCommand();
}

void Display_DrawArc(uint16 x, uint16 y, uint16 radius, uint16 startAngle, uint16 endAngle, uint16 resolution, uint8 transparent, uint8 solid)
{
    displayState.commandTx[0] = 's';
    displayState.commandTx[1] = x;
    displayState.commandTx[2] = x >> 8;
    displayState.commandTx[3] = y;
    displayState.commandTx[4] = y >> 8;
    displayState.commandTx[5] = radius;
    displayState.commandTx[6] = radius >> 8;
    displayState.commandTx[7] = startAngle;
    displayState.commandTx[8] = startAngle >> 8;
    displayState.commandTx[9] = endAngle;
    displayState.commandTx[10] = endAngle >> 8;
    displayState.commandTx[11] = resolution;
    displayState.commandTx[12] = resolution >> 8;
    displayState.commandTx[13] = transparent;
    displayState.commandTx[14] = solid;
    displayState.txCount = 15;
    displayState.rxCount = 0;
    
    Display_SendCommand();
}

void Display_Plot(uint16 x, uint16 y)
{
    displayState.commandTx[0] = 'z';
    displayState.commandTx[1] = x;
    displayState.commandTx[2] = x >> 8;
    displayState.commandTx[3] = y;
    displayState.commandTx[4] = y >> 8;
    displayState.txCount = 5;
    displayState.rxCount = 0;
    
    Display_SendCommand();
}

void Display_Print(const char* str, uint16 x, uint16 y, uint8 font, uint8 transparent)
{
    displayState.commandTx[0] = 'G';
    displayState.commandTx[1] = x;
    displayState.commandTx[2] = x >> 8;
    displayState.commandTx[3] = y;
    displayState.commandTx[4] = y >> 8;
    displayState.commandTx[5] = font;
    displayState.commandTx[6] = transparent;
    displayState.commandTx[7] = 0;
    displayState.txCount = 8;
    displayState.rxCount = 0;
    
    Display_SendCommandWithString(str);
}

void Display_PrintNumber(int16 number, uint16 x, uint16 y, uint8 font, uint8 transparent)
{
    char temp[12];
    
    NumberToString(number, temp, 12);
    Display_Print(temp, x, y, font, transparent);
}

void Display_PrintFloat(float32 number, uint8 numDecimals, uint16 x, uint16 y, uint8 font, uint8 transparent)
{
    char temp[20];
    
    FloatToString(number, numDecimals, temp, 20);
    Display_Print(temp, x, y, font, transparent);
}

bool Display_TouchCheck(void)
{
    uint8 rx[4];
    bool retval = false;
    uint16 bytesAvailable;
    
    displayState.commandTx[0] = 'O';
    displayState.txCount = 1;
    displayState.rxCount = 4;
    
    Display_SendCommand();
    
    // Check if we have at least 4 bytes in the buffer
    // (ReceiveReply should have put the 4 data bytes + ';' + '\n' in the buffer)
    bytesAvailable = RXCB_GetNumberBytes();
    
    if (bytesAvailable >= 4)
    {
        // Read the 4 data bytes directly from buffer (like Flowcode)
        // The ReceiveReply function has already put them in the buffer
        RXCB_GetArray(rx, 4);
        
        displayState.touchCoords[0] = rx[0] | (rx[1] << 8);
        displayState.touchCoords[1] = rx[2] | (rx[3] << 8);
        
        // Check if coordinates are valid (like Flowcode - just check >= 0)
        // -1 (0xFFFF) as signed int16 is < 0, so this check works correctly
        if ((displayState.touchCoords[0] >= 0) && (displayState.touchCoords[1] >= 0))
        {
            retval = true;
        }
        else
        {
            // Invalid coordinates (no touch - coordinates are -1 or out of range)
            displayState.touchCoords[0] = -1;
            displayState.touchCoords[1] = -1;
            retval = false;
        }
    }
    else
    {
        // Didn't receive enough data
        displayState.touchCoords[0] = -1;
        displayState.touchCoords[1] = -1;
        retval = false;
    }
    
    return retval;
}

uint16 Display_TouchReadCoord(uint8 axis)
{
    if (axis < 2)
    {
        return displayState.touchCoords[axis];
    }
    else
    {
        return 0;
    }
}

uint8 Font_ReadWidth(uint8 character)
{
    if (character < 33 || character > (33 + 95))
    {
        if (character == 32)
        {
            return FONT_SPACE_WIDTH;
        }
        else
        {
            return 5;  // Default width for out of range
        }
    }
    else
    {
        character = character - 33;
        if (character < sizeof(fontWidths))
        {
            return fontWidths[character];
        }
        else
        {
            return 5;
        }
    }
}

uint8 Font_ReadFontStat(uint8 index)
{
    if (index == 1)
    {
        return FONT_HEIGHT;
    }
    else
    {
        return 1;  // Space width
    }
}

