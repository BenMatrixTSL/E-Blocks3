# EB3Display PIC18F67K40 MPLABX Project

This is an MPLABX project for controlling the E-Blocks 3 Graphical Touchscreen Display using a PIC18F67K40 microcontroller. **This version has NO Flowcode dependencies** - it uses standard PIC UART communication.

## Project Structure

```
EB3Display_PIC18F67K40/
├── EB3Display_PIC18F67K40.X/
│   ├── main.c                    - Main application file
│   ├── EB3Display.h             - Header file with function declarations
│   ├── EB3Display.c             - Implementation file with display functions
│   ├── Makefile                 - Build configuration
│   └── nbproject/               - MPLABX project configuration files
└── README.md                    - This file
```

## Features

- **No Flowcode dependencies** - Uses standard PIC UART
- Simple, readable code suitable for beginners
- All display functions implemented
- Circular buffer for UART receive
- Touch screen support

## Device Configuration

- **Microcontroller**: PIC18F67K40
- **Clock Speed**: 64 MHz
- **UART Configuration**:
  - UART2: Connected to GLCD (RX on RG1, TX on RG0)
  - UART5: Connected to USB (RX on RG3, TX on RG2)
  - Baud Rate: 115200

## Pin Configuration

The project configures UART remapping:
- `RX2PPS = 0x31` - UART2 RX on RG1
- `RG0PPS = 0x0E` - UART2 TX on RG0
- `RX5PPS = 0x33` - UART5 RX on RG3
- `RG2PPS = 0x14` - UART5 TX on RG2

## Building the Project

1. Open MPLABX IDE
2. Open the project: `File > Open Project` and select `EB3Display.X`
3. Select the correct device: PIC18F67K40
4. Build the project: `Production > Build Main Project` (or press F11)

The compiled hex file will be located at:
```
EB3Display.X/dist/default/production/EB3Display.X.production.hex
```

## Programming the Device

After building the project, you can program the PIC18F67K40 using the `Program.bat` batch file.

### Using Program.bat

The `Program.bat` file is a convenience script that programs the device via serial port. You need to edit it with three parameters:

1. **COM Port**: The COM port number where your EB3 board is connected (e.g., `COM13`)
2. **Project Path**: The full path to the project's production folder (where the hex file is located)
3. **Hex File Name**: The name of the compiled hex file (without the `.hex` extension)

### Example

Edit `Program.bat` and update the parameters:

```batch
EB3_PIC_PROG/EB3_PIC_Prog.bat "COM13" "D:\Dev\Eblocks V3\External Compilers\MPLABX\EB3Display.X\dist\default\production\" "EB3Display.X.production"
```

**Parameters explained:**
- `"COM13"` - Replace with your actual COM port (check Device Manager in Windows)
- `"D:\Dev\Eblocks V3\External Compilers\MPLABX\EB3Display.X\dist\default\production\"` - Full path to the production folder (adjust to match your project location)
- `"EB3Display.X.production"` - The hex file name without `.hex` extension (this is the default name for MPLABX projects)

### Finding Your COM Port

1. Connect your EB3 board to your computer via USB
2. Open Device Manager in Windows
3. Look under "Ports (COM & LPT)" for your device
4. Note the COM port number (e.g., COM3, COM13, etc.)

### Running Program.bat

1. Make sure your EB3 board is connected and powered on
2. Double-click `Program.bat` or run it from the command line
3. The script will:
   - Build an image file from the hex file
   - Program the device via serial port at 115200 baud
   - Display progress messages

**Note**: The script uses the `EB3_PIC_PROG` folder which contains the programming tools (`mximagebuilder.exe` and `mxmdfu.exe`). Make sure this folder is present in the MPLABX directory.

## Using the Display Functions

### Initialization
```c
Display_Initialise();
```

### Drawing Functions
```c
Display_ClearDisplay();
Display_DrawRectangle(x1, y1, x2, y2, transparent, solid);
Display_DrawRoundedRectangle(x1, y1, x2, y2, radius, transparent, solid);
Display_DrawCircle(x, y, radius, transparent, solid);
Display_DrawEllipse(x, y, xRadius, yRadius, transparent, solid);
Display_DrawLine(x1, y1, x2, y2);
Display_DrawArc(x, y, radius, startAngle, endAngle, resolution, transparent, solid);
Display_Plot(x, y);
```

### Text Functions
```c
Display_Print("Hello", x, y, font, transparent);
Display_PrintNumber(number, x, y, font, transparent);
Display_PrintFloat(number, numDecimals, x, y, font, transparent);
```

### Touch Functions
```c
if (Display_TouchCheck())
{
    uint16 x = Display_TouchReadCoord(0);
    uint16 y = Display_TouchReadCoord(1);
}
```

### Color Functions
```c
Display_SetForegroundColour(red, green, blue);
Display_SetBackgroundColour(red, green, blue);
```

### Display Control Functions
```c
Display_SetDisplayOrientation(orientation);  // 0-3
Display_BacklightBrightness(brightness);     // 0-255
```

## Function Parameters

### Drawing Functions
- `transparent`: 0 = Use background color, 1 = Transparent
- `solid`: 0 = Outline only, 1 = Filled shape
- `font`: Font number (currently 0)
- `transparent` (text): 0 = Background drawn, 1 = Transparent background

### Orientation
- 0 = Default (0°)
- 1 = 90° clockwise
- 2 = 180°
- 3 = 270° clockwise

## Example Usage

```c
void main(void)
{
    // Initialize display
    Display_Initialise();
    
    // Set colors
    Display_SetForegroundColour(255, 255, 255);  // White
    Display_SetBackgroundColour(0, 0, 0);        // Black
    
    // Clear display
    Display_ClearDisplay();
    
    // Draw a filled rectangle
    Display_DrawRectangle(10, 10, 100, 60, 0, 1);
    
    // Print text
    Display_Print("Hello PIC!", 10, 80, 0, 0);
    
    // Main loop
    while(1)
    {
        // Check for touch
        if (Display_TouchCheck())
        {
            uint16 x = Display_TouchReadCoord(0);
            uint16 y = Display_TouchReadCoord(1);
            
            // Draw circle at touch point
            Display_DrawCircle(x, y, 5, 0, 1);
        }
        
        DelayMs(10);
    }
}
```

## Troubleshooting

1. **Build Errors**: Make sure you have XC8 compiler installed and configured
2. **UART Issues**: Verify the UART pin configuration matches your hardware setup
3. **Display Not Responding**: 
   - Check the serial connection
   - Verify baud rate is 115200
   - Ensure display is powered on
   - Check that UART2 is correctly configured

## Notes

- The code uses a simple delay function - you may need to adjust the delay loop values based on your exact clock speed
- The UART receive uses a circular buffer with interrupt support (interrupt handler included in main.c)
- Font support is simplified - only basic ASCII characters are supported
- All functions use standard C types (uint8, uint16, etc.) defined in the header file

## License

This code is provided as-is for educational purposes.
