/*
 * bootloader.h
 *
 *  Created on: Nov 25, 2026
 *      Author: Bhanu
 */

#ifndef INC_BOOTLOADER_H_
#define INC_BOOTLOADER_H_
#include<stdint.h>
void Bootloader_command(void);
void Bootloader_receivetest(void);
uint32_t Bootloader_receiveFirmwaresize(void);
void Bootloader_receivefirmware(uint32_t firmware_size);
uint32_t Bootloader_readword(uint32_t index);
uint8_t Bootloader_validatestack(uint32_t stackaddress);
uint8_t Bootloader_validateresethandler(uint32_t resethandler);
uint32_t Bootloader_receiveCRC(void);
void Bootloader_programfirmware(uint32_t firmware_size);
void Bootloader_JumpToApplication(void);

#endif /* INC_BOOTLOADER_H_ */
