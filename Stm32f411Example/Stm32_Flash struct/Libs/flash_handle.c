/*
 * flash_handle.c
 *
 *  Created on: Nov 14, 2025
 *      Author: Art laptop
 */

#ifndef FLASH_HANDLE_C_
#define FLASH_HANDLE_C_

#include "flash_handle.h"
#include <stddef.h>  // for offsetof


uint8_t write_flash(uint8_t *data, uint32_t address, uint32_t length) {
	  if (length == 0 || data == NULL) return 4; // invalid input

	    HAL_FLASH_Unlock();

	    HAL_StatusTypeDef status;
	    for (uint32_t i = 0; i < length; i++) {
	        status = HAL_FLASH_Program(FLASH_TYPEPROGRAM_BYTE, address + i, data[i]);
	        if (status != HAL_OK) {
	            HAL_FLASH_Lock();
	            return status;  // HAL_ERROR, HAL_BUSY, or HAL_TIMEOUT
	        }
	    }

	    HAL_FLASH_Lock();
	    return HAL_OK;
}

void flash_erase_sector(uint32_t sector_address) {
    HAL_FLASH_Unlock();

    FLASH_EraseInitTypeDef eraseInit;
    uint32_t sectorError;

    eraseInit.TypeErase = FLASH_TYPEERASE_SECTORS;
    eraseInit.Sector = FLASH_SECTOR_6;       // replace with correct sector
    eraseInit.NbSectors = 1;
    eraseInit.VoltageRange = FLASH_VOLTAGE_RANGE_3; // 2.7 to 3.6 V

    if(HAL_FLASHEx_Erase(&eraseInit, &sectorError) != HAL_OK){
        // handle error
    }

    HAL_FLASH_Lock();
}


// Generic function to write any struct field gradually
void flash_write_field_safe(uint32_t flash_base, void *struct_base, void *field_ptr, size_t field_size) {
    // Compute offset of field in struct
    size_t offset = (uint8_t*)field_ptr - (uint8_t*)struct_base;
    uint8_t *flash_ptr = (uint8_t*)(flash_base + offset);
    uint8_t *data_ptr = (uint8_t*)field_ptr;

    HAL_FLASH_Unlock();
    for (size_t i = 0; i < field_size; i++) {
        if (flash_ptr[i] == 0xFF) {  // Only program erased bytes
            HAL_FLASH_Program(FLASH_TYPEPROGRAM_BYTE, (uint32_t)&flash_ptr[i], data_ptr[i]);
        }
    }
    HAL_FLASH_Lock();
}

uint8_t is_field_initialized(void *field_ptr, size_t field_size) {
    uint8_t *ptr = (uint8_t*)field_ptr;
    for (size_t i = 0; i < field_size; i++) {
        if (ptr[i] != 0xFF) {
            return 1; // initialized
        }
    }
    return 0; // uninitialized (all 0xFF)
}

static inline uint32_t flash_get_field_address(uint32_t flash_base, void *struct_base, void *field_ptr) {
    size_t offset = (uint8_t*)field_ptr - (uint8_t*)struct_base;
    return flash_base + offset;
}

void flash_write_bit_in_field(uint32_t flash_base, void *struct_base, void *field_ptr, uint8_t bit_index, uint8_t value) {
    if(bit_index >= 64) return;

    uint32_t flash_addr = flash_get_field_address(flash_base, struct_base, field_ptr);
    uint8_t *flash_ptr = (uint8_t*)flash_addr;

    uint64_t current = *(uint64_t*)flash_ptr;
    uint64_t mask = 1ULL << bit_index;
    uint64_t new_value = value ? (current | mask) : (current & ~mask);

    // Only program bytes where bits change from 1->0
    HAL_FLASH_Unlock();
    uint8_t *curr_bytes = (uint8_t*)&current;
    uint8_t *new_bytes  = (uint8_t*)&new_value;

    for(int i = 0; i < 8; i++) {
        if((curr_bytes[i] & new_bytes[i]) != curr_bytes[i]) { // only 1->0
            HAL_FLASH_Program(FLASH_TYPEPROGRAM_BYTE, (uint32_t)&flash_ptr[i], new_bytes[i]);
        }
    }
    HAL_FLASH_Lock();
}

// Read a bit from a uint64_t field in flash
uint8_t flash_read_bit_in_field(uint32_t flash_base, void *struct_base, void *field_ptr, uint8_t bit_index) {
    if(bit_index >= 64) return 0;
    uint32_t flash_addr = flash_get_field_address(flash_base, struct_base, field_ptr);
    uint64_t value = *(uint64_t*)flash_addr;
    return (value >> bit_index) & 1;
}



#endif /* FLASH_HANDLE_C_ */
