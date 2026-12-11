# UART Communication Between Two MSP430F249 Microcontrollers (Proteus)

Open-ended lab for **CSE-307L Microprocessor Based System Design Lab** (Spring 2026).
Two MSP430F249 microcontrollers are connected by UART in a Proteus simulation. One keeps sending a text message,
the other receives it and shows it on a 16x2 LCD.

## How it works
- **Transmitter** (`firmware/transmitter/`): configures the USCI_A0 UART at **9600 baud** (1 MHz SMCLK, divider 104) and sends
  `Hello World!` followed by a newline, one character at a time through `UCA0TXBUF`. It waits for `UCA0TXIFG` before every
  character, adds a short delay between characters, and repeats the message about once a second.
- **Receiver** (`firmware/receiver/`): sets up the same UART settings and reads characters by polling `UCA0RXIFG` (no interrupts)
  until a newline arrives. The text is then written to the first row of the LCD. At start-up the LCD shows `Waiting...`.
- **LCD driver** (`lcd.c`, `lcd.h`): HD44780 16x2 display in **4-bit mode**. Data lines D4-D7 are on P2.4-P2.7,
  `RS` is on P2.0 and `EN` on P2.1. Each byte is sent as two nibbles, and the start-up sequence follows the usual
  `0x30, 0x30, 0x30, 0x20` power-up steps before the function-set (`0x28`), display-on, entry-mode and clear commands.

UART pins are P3.4 (TXD) and P3.5 (RXD), connected crosswise between the two chips, and both chips share a common ground.

## Files
- `uart-lcd.pdsprj` - the Proteus project (schematic and firmware for both microcontrollers)
- `firmware/transmitter/` - `main.c`, `transmitter.c` (UART init and send functions), `uart.h`
- `firmware/receiver/` - `main.c`, `receive.c` (UART init and receive functions), `lcd.c`, `lcd.h`, `uart.h`

The C files are the same as the ones stored inside the project file, copied out so they are easy to read.

## Running it
1. Open `uart-lcd.pdsprj` in Proteus (it needs the MSP430 VSM models).
2. Press play. The LCD on the receiver shows `Waiting...` and then the received message.

## Notes
- The receiver polls for new bytes instead of using a UART interrupt, because RX interrupts did not trigger reliably in the Proteus MSP430 model.
- The LCD is not cleared between messages, the new text is written over the old text at the same position.
