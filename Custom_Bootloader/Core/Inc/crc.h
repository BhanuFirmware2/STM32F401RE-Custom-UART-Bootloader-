/*
 * crc.h
 *
 *  Created on: Nov 28, 2026
 *      Author: Bhanu
 */

#ifndef INC_CRC_H_
#define INC_CRC_H_

#include<stdint.h>
void CRC_Init(void);
uint32_t CRC_cal_word(uint32_t data);
uint32_t CRC_cal_firmware(const uint8_t *data,uint32_t length);


#endif
