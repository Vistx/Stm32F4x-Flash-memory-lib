/*
 * flash_handle.h
 *
 *  Created on: Nov 14, 2025
 *      Author: Art laptop
 */

#ifndef FLASH_HANDLE_H_
#define FLASH_HANDLE_H_

#include "stm32f4xx_hal.h"

typedef struct {
    uint32_t id;
    uint16_t counter;
    float temperature;
    uint8_t flags;
    uint64_t b_flags;
} MyData_t;
uint8_t write_flash(uint8_t *,uint32_t,uint32_t );
HAL_StatusTypeDef HAL_FLASH_Unlock(void);
void flash_erase_sector(uint32_t );
void flash_write_field_safe(uint32_t , void *, void *, size_t );
uint8_t is_field_initialized(void *, size_t );
uint8_t flash_read_bit_in_field(uint32_t , void *, void *, uint8_t ) ;
void flash_write_bit_in_field(uint32_t , void *, void *, uint8_t , uint8_t ) ;
#endif /* FLASH_HANDLE_H_ */
