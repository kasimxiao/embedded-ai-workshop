---
inclusion: manual
---

# BMP280 气压传感器 - 开发指南

## 硬件信息
- 传感器型号: Bosch BMP280 (气压 + 温度)
- 接口: I2C2 (`I2C_INSTANCE_2`)
- 7-bit 地址: 0x76 (SDO 接 GND), 备选 0x77 (SDO 接 VDD)
- 供电: 1.71V - 3.6V
- 最大 I2C 时钟: 3.4MHz (本项目使用 400kHz)

## 项目集成要求

### 命名规范
遵循项目 `module_action_object` 命名风格:
- 函数: `bmp280_init()`, `bmp280_read_pressure()`, `bmp280_read_temperature()`
- 类型: `bmp280_data_t`
- 宏: `BMP280_I2C_ADDR`, `BMP280_REG_CHIP_ID`

### 文件结构
- 头文件: `include/drivers/bmp280.h`
- 源文件: `src/drivers/bmp280.c`
- 寄存器文档: `docs/bmp280_registers.md`
- 单元测试: `tests/test_bmp280.c`

### HAL 层调用
使用 `hal_i2c.h` 提供的接口，通过 `I2C_INSTANCE_2` 访问:
```c
hal_i2c_write_read(I2C_INSTANCE_2, BMP280_I2C_ADDR,
                   &reg_addr, 1, buf, len, 100);
```

### 数据结构 (参考 sht30_data_t 风格)
```c
typedef struct {
    int32_t  pressure;      /* 单位: Pa (例: 101325 = 1013.25 hPa) */
    int16_t  temperature;   /* 单位: 0.01 degC (例: 2550 = 25.50°C) */
} bmp280_data_t;
```

## BMP280 关键寄存器

| 寄存器         | 地址   | 说明                          |
|---------------|--------|-------------------------------|
| chip_id       | 0xD0   | 固定值 0x58                    |
| reset         | 0xE0   | 写 0xB6 执行软复位              |
| status        | 0xF3   | bit3: measuring, bit0: im_update |
| ctrl_meas     | 0xF4   | 过采样 + 工作模式配置            |
| config        | 0xF5   | 待机时间 + IIR 滤波器配置        |
| press_msb     | 0xF7   | 气压数据 [19:12]               |
| press_lsb     | 0xF8   | 气压数据 [11:4]                |
| press_xlsb    | 0xF9   | 气压数据 [3:0]                 |
| temp_msb      | 0xFA   | 温度数据 [19:12]               |
| temp_lsb      | 0xFB   | 温度数据 [11:4]                |
| temp_xlsb     | 0xFC   | 温度数据 [3:0]                 |
| calib00-25    | 0x88-0xA1 | 校准参数 (出厂写入)           |

## 补偿算法
BMP280 的原始数据需要通过出厂校准参数进行补偿计算:
- 温度补偿: 使用 dig_T1, dig_T2, dig_T3 三个参数
- 气压补偿: 使用 dig_P1 ~ dig_P9 九个参数
- 必须先计算温度 (得到 t_fine)，再用 t_fine 计算气压
- 使用 32-bit 整数运算，避免浮点 (符合项目无 FPU 使用约定)

## 约束提醒
- 禁止动态内存分配 (malloc/free)
- 所有缓冲区静态分配
- 函数不超过 50 行
- 使用 stdint.h 类型
- 通过 HAL 层访问外设，不直接操作寄存器
