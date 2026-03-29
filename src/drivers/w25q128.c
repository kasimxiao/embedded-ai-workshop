#include "drivers/w25q128.h"
#include "hal/hal_spi.h"

#define W25Q_SPI        SPI_INSTANCE_1
#define W25Q_TIMEOUT    1000

/* Commands */
#define CMD_WRITE_ENABLE    0x06
#define CMD_WRITE_DISABLE   0x04
#define CMD_READ_STATUS_1   0x05
#define CMD_READ_DATA       0x03
#define CMD_PAGE_PROGRAM    0x02
#define CMD_SECTOR_ERASE    0x20
#define CMD_BLOCK_ERASE     0xD8
#define CMD_CHIP_ERASE      0xC7
#define CMD_READ_JEDEC_ID   0x9F

/* Status register bits */
#define STATUS_BUSY         0x01
#define STATUS_WEL          0x02

static hal_status_t w25q128_write_enable(void)
{
    uint8_t cmd = CMD_WRITE_ENABLE;
    hal_spi_cs_low(W25Q_SPI);
    hal_status_t ret = hal_spi_transmit(W25Q_SPI, &cmd, 1, W25Q_TIMEOUT);
    hal_spi_cs_high(W25Q_SPI);
    return ret;
}

static uint8_t w25q128_read_status(void)
{
    uint8_t cmd = CMD_READ_STATUS_1;
    uint8_t status = 0;
    hal_spi_cs_low(W25Q_SPI);
    hal_spi_transmit(W25Q_SPI, &cmd, 1, W25Q_TIMEOUT);
    hal_spi_receive(W25Q_SPI, &status, 1, W25Q_TIMEOUT);
    hal_spi_cs_high(W25Q_SPI);
    return status;
}

hal_status_t w25q128_init(void)
{
    hal_status_t ret = hal_spi_init(W25Q_SPI, 10000000); /* 10MHz */
    if (ret != HAL_OK) return ret;

    /* Verify chip ID */
    w25q128_id_t id;
    ret = w25q128_read_id(&id);
    if (ret != HAL_OK) return ret;

    if (id.manufacturer_id != W25Q128_MANUFACTURER_ID ||
        id.device_id != W25Q128_DEVICE_ID) {
        return HAL_ERROR;
    }

    return HAL_OK;
}

hal_status_t w25q128_read_id(w25q128_id_t *id)
{
    uint8_t cmd = CMD_READ_JEDEC_ID;
    uint8_t buf[3];

    hal_spi_cs_low(W25Q_SPI);
    hal_spi_transmit(W25Q_SPI, &cmd, 1, W25Q_TIMEOUT);
    hal_status_t ret = hal_spi_receive(W25Q_SPI, buf, 3, W25Q_TIMEOUT);
    hal_spi_cs_high(W25Q_SPI);

    if (ret == HAL_OK) {
        id->manufacturer_id = buf[0];
        id->device_id = ((uint16_t)buf[1] << 8) | buf[2];
    }
    return ret;
}

hal_status_t w25q128_read(uint32_t addr, uint8_t *buf, uint32_t len)
{
    uint8_t cmd[4];
    cmd[0] = CMD_READ_DATA;
    cmd[1] = (addr >> 16) & 0xFF;
    cmd[2] = (addr >> 8) & 0xFF;
    cmd[3] = addr & 0xFF;

    hal_spi_cs_low(W25Q_SPI);
    hal_spi_transmit(W25Q_SPI, cmd, 4, W25Q_TIMEOUT);
    hal_status_t ret = hal_spi_receive(W25Q_SPI, buf, (uint16_t)len, W25Q_TIMEOUT);
    hal_spi_cs_high(W25Q_SPI);

    return ret;
}

hal_status_t w25q128_page_program(uint32_t addr, const uint8_t *buf, uint16_t len)
{
    if (len == 0 || len > W25Q128_PAGE_SIZE) return HAL_ERROR;

    hal_status_t ret = w25q128_write_enable();
    if (ret != HAL_OK) return ret;

    uint8_t cmd[4];
    cmd[0] = CMD_PAGE_PROGRAM;
    cmd[1] = (addr >> 16) & 0xFF;
    cmd[2] = (addr >> 8) & 0xFF;
    cmd[3] = addr & 0xFF;

    hal_spi_cs_low(W25Q_SPI);
    hal_spi_transmit(W25Q_SPI, cmd, 4, W25Q_TIMEOUT);
    ret = hal_spi_transmit(W25Q_SPI, buf, len, W25Q_TIMEOUT);
    hal_spi_cs_high(W25Q_SPI);

    return ret;
}

hal_status_t w25q128_sector_erase(uint32_t addr)
{
    hal_status_t ret = w25q128_write_enable();
    if (ret != HAL_OK) return ret;

    uint8_t cmd[4];
    cmd[0] = CMD_SECTOR_ERASE;
    cmd[1] = (addr >> 16) & 0xFF;
    cmd[2] = (addr >> 8) & 0xFF;
    cmd[3] = addr & 0xFF;

    hal_spi_cs_low(W25Q_SPI);
    ret = hal_spi_transmit(W25Q_SPI, cmd, 4, W25Q_TIMEOUT);
    hal_spi_cs_high(W25Q_SPI);

    return ret;
}

hal_status_t w25q128_block_erase(uint32_t addr)
{
    hal_status_t ret = w25q128_write_enable();
    if (ret != HAL_OK) return ret;

    uint8_t cmd[4];
    cmd[0] = CMD_BLOCK_ERASE;
    cmd[1] = (addr >> 16) & 0xFF;
    cmd[2] = (addr >> 8) & 0xFF;
    cmd[3] = addr & 0xFF;

    hal_spi_cs_low(W25Q_SPI);
    ret = hal_spi_transmit(W25Q_SPI, cmd, 4, W25Q_TIMEOUT);
    hal_spi_cs_high(W25Q_SPI);

    return ret;
}

hal_status_t w25q128_chip_erase(void)
{
    hal_status_t ret = w25q128_write_enable();
    if (ret != HAL_OK) return ret;

    uint8_t cmd = CMD_CHIP_ERASE;
    hal_spi_cs_low(W25Q_SPI);
    ret = hal_spi_transmit(W25Q_SPI, &cmd, 1, W25Q_TIMEOUT);
    hal_spi_cs_high(W25Q_SPI);

    return ret;
}

bool w25q128_is_busy(void)
{
    return (w25q128_read_status() & STATUS_BUSY) != 0;
}

hal_status_t w25q128_wait_ready(uint32_t timeout_ms)
{
    uint32_t start = hal_get_tick();
    while (w25q128_is_busy()) {
        if ((hal_get_tick() - start) >= timeout_ms) {
            return HAL_TIMEOUT;
        }
        hal_delay_ms(1);
    }
    return HAL_OK;
}
