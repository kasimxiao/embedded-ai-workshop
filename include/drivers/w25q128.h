#ifndef W25Q128_H
#define W25Q128_H

#include "hal/hal_common.h"

/* W25Q128 capacity and geometry */
#define W25Q128_PAGE_SIZE       256
#define W25Q128_SECTOR_SIZE     4096
#define W25Q128_BLOCK_SIZE      65536
#define W25Q128_TOTAL_SIZE      (16 * 1024 * 1024)  /* 16MB */

/* JEDEC ID */
#define W25Q128_MANUFACTURER_ID 0xEF
#define W25Q128_DEVICE_ID       0x4018

typedef struct {
    uint8_t manufacturer_id;
    uint16_t device_id;
} w25q128_id_t;

hal_status_t w25q128_init(void);
hal_status_t w25q128_read_id(w25q128_id_t *id);
hal_status_t w25q128_read(uint32_t addr, uint8_t *buf, uint32_t len);
hal_status_t w25q128_page_program(uint32_t addr, const uint8_t *buf, uint16_t len);
hal_status_t w25q128_sector_erase(uint32_t addr);
hal_status_t w25q128_block_erase(uint32_t addr);
hal_status_t w25q128_chip_erase(void);
bool w25q128_is_busy(void);
hal_status_t w25q128_wait_ready(uint32_t timeout_ms);

#endif /* W25Q128_H */
