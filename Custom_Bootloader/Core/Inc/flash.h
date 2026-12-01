/*
 * flash.h
 *
 *  Created on: Nov 27, 2026
 *      Author: Bhanu
 */

#ifndef INC_FLASH_H_
#define INC_FLASH_H_

#include<stdint.h>

void Flash_unlock(void);
void Flash_lock(void);
void Flash_Eraseapplication(void);
void Flash_writeword(uint32_t address,uint32_t data);



#endif /* INC_FLASH_H_ */
