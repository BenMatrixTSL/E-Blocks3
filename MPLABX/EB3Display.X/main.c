/*
  EB3Display_PIC18F67K40 - Main file for E-Blocks 3 Display project
  Device: PIC18F67K40
  Uses standard PIC UART (no Flowcode dependencies)
*/

#include "EB3Display.h"
#include <xc.h>


// Main function
void main(void)
{
    // Setup input pins as digital
    ANSELA = 0x00;
    ANSELB = 0x00;
    ANSELD = 0x00;
    ANSELE = 0x00;
    ANSELF = 0x00;
    ANSELG = 0x00;

    // Setup UART Remapping UART2=GLCD, UART5=USB
    // RX2PPS = 0x31 means UART2 RX on RG1
    // RG0PPS = 0x0E means UART2 TX on RG0
    RX2PPS = 0x31;
    RG0PPS = 0x0E;
    RX5PPS = 0x33;
    RG2PPS = 0x14;

    // Initialize the display
    Display_Initialise();

    // Example: Set colors and draw something
    Display_SetForegroundColour(255, 255, 255);  // White
    Display_SetBackgroundColour(0, 0, 0);        // Black
    
    // Draw a rectangle
    Display_DrawRectangle(10, 10, 100, 60, 0, 1);  // Filled rectangle
    
    // Print some text
    Display_SetForegroundColour(255, 0, 0);  // Red
    Display_Print("Hello World!", 10, 80, 0, 0);

    Display_SetForegroundColour(0, 0, 255);  // Blue
    
    // Main loop
    while(1)
    {
        // Check for touch input
        if (Display_TouchCheck())
        {
            uint16 touchX = Display_TouchReadCoord(0);
            uint16 touchY = Display_TouchReadCoord(1);
            
            // Draw a circle at touch location
            Display_DrawCircle(touchX, touchY, 5, 0, 1);
        }
        
        // Small delay
        DelayMs(10);
    }
}

// Interrupt handler for UART2 receive
void __interrupt() InterruptHandler(void)
{
    // UART2 receive interrupt
    if (PIR3bits.RC2IF)
    {   
        // Check for errors first (before reading RC2REG)
        if (RC2STAbits.OERR)
        {
            // Overrun error - clear it by toggling CREN
            RC2STAbits.CREN = 0;  // Disable receive
            RC2STAbits.CREN = 1;  // Re-enable receive to clear OERR
            // Still need to read RC2REG to clear the interrupt flag
            uint8 dummy = RC2REG;
        }
        else if (RC2STAbits.FERR)
        {
            // Framing error - read and discard the byte
            uint8 dummy = RC2REG;
        }
        else
        {           
            // No error - read the byte and put it in circular buffer
            uint8 receivedByte = RC2REG;
            RXCB_PutByte(receivedByte);
        }
        
        // Clear interrupt flag (reading RC2REG also clears it, but be explicit)
        PIR3bits.RC2IF = 0;
    }
}
