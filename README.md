# ECE 528/L - Robotics and Embedded Systems with Lab
**CSU Northridge**

**Department of Electrical and Computer Engineering**

## Lab 4 - Wireless Control (Bluetooth Low Energy)
This lab adds a UART driver for the Adafruit Bluefruit LE UART Friend module so the TI-RSLK MAX robot can be controlled from a phone using the Bluefruit Connect app.

It interfaces with the following:

* User LEDs of the TI MSP432 LaunchPad
* Digilent PMOD SWT 
* Pololu Gearmotor with Encoder
* Adafruit Bluefruit LE UART Friend - Bluetooth Low Energy (BLE) Module - [Product Link](https://www.adafruit.com/product/2479)



## Wiring
| Adafruit BLE UART Module | MSP432 LaunchPad Pin |
|---|---|
| MOD | P1.6 |
| CTS | GND |
| TXO | P9.6 (PM_UCA3RXD) |
| RXI | P9.7 (PM_UCA3TXD) |
| VIN | 3.3V |
| RTS | Not connected |
| GND | GND |
| DFU | Not connected |

| PMOD SWT | MSP432 LaunchPad Pin |
|---|---|
| SW1 - SW4 | P10.0 - P10.3 |
| Pin 5 | GND |
| Pin 6 | 3.3V |

## BLE UART Driver (`BLE_UART.c`)
EUSCI_A3 is configured for UART: 9600 baud, 8 data bits, no parity, 1 stop bit, LSB first, SMCLK (12 MHz) clock source.

| Function | Description |
|---|---|
| `BLE_UART_Init` | Configures EUSCI_A3 and P9.6/P9.7, and sets P1.6 (MOD) as an output |
| `BLE_UART_InChar` / `BLE_UART_OutChar` | Receive / transmit one byte (polling) |
| `BLE_UART_InString` | Reads characters until a Line Feed and returns the string length |
| `BLE_UART_InPacket` | Discards bytes until `!`, then reads one 5-byte Controller packet |
| `BLE_UART_OutString` | Transmits a null-terminated string |
| `Check_BLE_UART_Data` | Returns 1 if a command string is found in the buffer (`strstr`) |
| `BLE_UART_Reset` | Sends `ATZ` in CMD mode to reset the module, then returns to DATA mode |
| `Uart_trans_swt` | Transmits one byte selected by the PMOD SWT switches (Task 6.1 Part B) |

## Tasks

### Task 6.1 Part A - Fixed byte transmission
Transmits `0xAA`, `0x55`, `0xFF`, `0x00` on P9.7 with a 500 ms delay between bytes for oscilloscope capture. At 9600 baud one bit is about 104.2 µs and one frame (start + 8 data + stop) is about 1.04 ms.

Each capture is labeled with the start bit, data bits (D0 - D7, sent LSB first), stop bit, and bit period.

| Byte | Binary | Measured Bit Period |
|---|---|---|
| `0xAA` | 1010_1010 | 104µs |
| `0x55` | 0101_0101 | 104µs |
| `0xFF` | 1111_1111 | 104µs |
| `0x00` | 0000_0000 | 104µs |

#### 0xAA
![UART frame for 0xAA](images/part_a_0xAA.JPG)

#### 0x55
![UART frame for 0x55](images/part_a_0x55.JPG)

#### 0xFF
![UART frame for 0xFF](images/part_a_0xFF.JPG)

#### 0x00
![UART frame for 0x00](images/part_a_0x00.JPG)

### Task 6.1 Part B - Switch-selected transmission
Reads the PMOD SWT every 100 ms and transmits one byte:

| Active Switch | Byte |
|---|---|
| SW1 only | `0xAA` |
| SW2 only | `0x10` |
| SW3 only | `0xF0` |
| SW4 only | `0x0F` |
| Any other combination | `0x00` |

#### SW1 - 0xAA
![UART frame for SW1 (0xAA)](images/part_b_sw1_0xAA.JPG)

#### SW2 - 0x10
![UART frame for SW2 (0x10)](images/part_b_sw2_0x10.JPG)

#### SW3 - 0xF0
![UART frame for SW3 (0xF0)](images/part_b_sw3_0xF0.JPG)

#### SW4 - 0x0F
![UART frame for SW4 (0x0F)](images/part_b_sw4_0x0F.JPG)

#### Other combination - 0x00
![UART frame for other switch combination (0x00)](images/part_b_other_0x00.JPG)

### Task 6.2 - Arrow button motor control

| Button | Pressed | Released |
|---|---|---|
| Up (`5`) | Forward | Stop |
| Down (`6`) | Backward | Stop |
| Left (`7`) | Rotate left | Stop |
| Right (`8`) | Rotate right | Stop |


