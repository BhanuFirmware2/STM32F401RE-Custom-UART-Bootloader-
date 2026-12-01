# STM32F401RE Custom UART Bootloader

## Project Overview

This project implements a custom UART bootloader for the STM32F401RE microcontroller.

Initially, an LED blinking application is running on the microcontroller. Normally, updating the application requires connecting the programmer and flashing the new firmware.

To avoid this, I developed a custom bootloader that allows firmware updates through UART without using an external programmer for every update.

The bootloader receives new firmware from a PC, validates it, erases the old application, and programs the new firmware into Flash memory.

## Features

- Custom bare-metal UART bootloader.
- Firmware update through UART communication.
- Firmware size validation.
- Stack Pointer and Reset Handler validation.
- CRC32 firmware verification.
- Internal Flash erase and programming.
- Jump to the application without using an external programmer for the update.

## Hardware Requirements

- STM32 Nucleo-F401RE Development Board
- USB-to-UART communication (if required)
- LED for application testing
- USB cable

## Software Requirements

- STM32CubeIDE
- Embedded C
- Real Term
- PC for sending firmware through UART

## Flash Memory Layout

| Memory Region | Start Address | Size |
|---|---|---|
| Bootloader | `0x08000000` | 32 KB |
| Application | `0x08008000` | Remaining Flash |

The bootloader and application are stored in separate Flash memory regions.

## Bootloader Commands

After power-on or reset, the microcontroller starts executing the custom bootloader.

The bootloader waits for a command from the PC through UART.

| Command | Description |
|---|---|
| C | Check Bootloader Status |
| U | Update Application Firmware |
| R | Run Application |

## Working Principle

### 1. Bootloader Startup

- After power-on or reset, the microcontroller starts executing the bootloader from `0x08000000`.
- The bootloader initializes UART communication.
- It waits for a command from the PC.

### 2. Check Status (C)

- The PC sends the `C` command.
- The bootloader responds with its status through UART.

### 3. Update Firmware (U)

When the PC sends the `U` command:

1. The bootloader receives the new firmware size through UART.
2. It validates the received firmware size.
3. It receives the firmware binary file (`.bin`) and stores it in RAM.
4. It validates the application's Stack Pointer and Reset Handler addresses.
5. It calculates the CRC32 value and compares it with the CRC received from the PC.
6. If all validations are successful, it erases the application Flash memory.
7. It programs the new firmware into the application Flash region.

### 4. Run Application (R)

- The PC sends the `R` command.
- The bootloader reads the application's initial Stack Pointer and Reset Handler from its vector table.
- It updates the Vector Table Offset Register (VTOR).
- It sets the Main Stack Pointer (MSP).
- It jumps to the application's Reset Handler.
- The new application starts executing.

## Bootloader Update Flow

```text
       Power ON / Reset
              |
              v
       Custom Bootloader
              |
              v
       Initialize UART
              |
              v
       Wait for Command
              |
       +------+------+
       |      |      |
       C      U      R
       |      |      |
       v      v      v
    Check   Receive  Jump to
    Status  Firmware Application
              |
              v
        Validate Size
              |
              v
        Store in RAM
              |
              v
       Validate SP and
       Reset Handler
              |
              v
         CRC32 Check
              |
              v
       Erase Application
              |
              v
       Program New Firmware
              |
              v
       Send R Command
              |
              v
       Run New Application
```

## Important Registers Used

| Register | Purpose |
|---|---|
| `USART2_SR` | UART communication status |
| `USART2_DR` | UART data transmission and reception |
| `FLASH_KEYR` | Flash memory unlock |
| `FLASH_CR` | Flash erase and programming control |
| `FLASH_SR` | Flash operation status |
| `CRC_DR` | CRC32 calculation |
| `SCB->VTOR` | Application vector table address |
| `MSP` | Main Stack Pointer |

## Technologies Used

- Embedded C
- Bare-Metal Register Programming
- STM32F401RE
- ARM Cortex-M4
- UART Communication
- CRC32
- Internal Flash Memory
- Interrupts and Memory Management

## Concepts Learned

- Custom Bootloader Development
- UART Firmware Transfer
- Firmware Validation
- CRC32 Error Detection
- Flash Memory Erase and Programming
- Application Vector Table
- Stack Pointer and Reset Handler
- Application Jump using VTOR and MSP

## Conclusion

Developed a custom UART bootloader that updates application firmware through serial communication without requiring an external programmer for each firmware update. This project demonstrates firmware transfer, validation, Flash programming, and application execution on the STM32F401RE.

## Author

**R. Bhanu Prakash**
