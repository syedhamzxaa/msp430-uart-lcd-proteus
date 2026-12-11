# UART Communication Between Two MSP430F249 Microcontrollers (Proteus)

Open-ended lab for **CSE-307L Microprocessor Based System Design Lab** (Spring 2026).
Two MSP430F249 microcontrollers are connected by UART in a Proteus simulation. One sends a text message
over and over, the other receives it and shows it on a 16x2 LCD.

## How it works
- **Transmitter** (`firmware/transmitter/main.c`): sets up the USCI_A0 UART (clock source SMCLK, 1 MHz calibrated DCO, baud-rate divider 208)
  and sends the string `HELLO MSP430` one character at a time through `UCA0TXBUF`, followed by a `\0` to mark the end of the string.
  It waits for `UCA0TXIFG` before each character, then pauses before sending the message again.
- **Receiver** (`firmware/receiver/main.c`): sets up the same UART and waits for characters by polling `UCA0RXIFG` (no interrupts).
  It collects them in a 16 character buffer, and when the `\0` arrives it clears the LCD and prints the message.
  The LCD shows `Waiting...` until the first message arrives, and an LED on P4.0 toggles for every received byte.
- **LCD driver** (`firmware/receiver/lcd.c`, `lcd.h`): HD44780 16x2 display in 8-bit mode, data on Port 1, `EN` on P2.0 and `RS` on P2.1.

UART pins are P3.4 (TXD) and P3.5 (RXD), cross-connected between the two chips.

## Files
- `uart-lcd.pdsprj` - the Proteus project (schematic and firmware for both microcontrollers)
- `firmware/` - the C source of both programs, copied out of the project so they are easy to read

## Running it
1. Open `uart-lcd.pdsprj` in Proteus (I used Proteus Professional with VSM Studio for the MSP430).
2. Press play. The LCD on the receiver should show `Waiting...` and then `HELLO MSP430`.

The source in `firmware/` is the same as what is stored inside the project file, so you can also build it separately
in Code Composer Studio for the MSP430F249.

## Notes
- The receiver reads bytes by polling instead of using a UART interrupt, because RX interrupts did not trigger reliably in the Proteus MSP430 model.
- The LCD is driven in 8-bit mode, so it uses a full port (8 pins) of the receiver.
