# Lab 2: Datasheet to Driver - AI 驱动代码生成

> 时间：25 分钟 | 难度：中等

## 学习目标

- 学会将 Datasheet 关键信息文本化，供 AI 使用
- 让 AI 生成完整的外设驱动代码（含 CRC 校验）
- 在 Host 端运行单元测试验证驱动逻辑

## 任务

为 SHT30 温湿度传感器编写完整的 I2C 驱动。

头文件 `include/drivers/sht30.h` 已经定义好了接口，
你需要让 Claude 生成 `src/drivers/sht30.c` 的实现。

## 练习步骤

### Step 1: 让 Kiro 阅读相关文档 (3 分钟)

```
请阅读以下文件，理解 SHT30 传感器的接口规范：
1. #docs/sht30_registers.md - 传感器寄存器定义
2. #include/drivers/sht30.h - 需要实现的接口
3. #include/hal/hal_i2c.h - 可用的 I2C HAL 函数
```

### Step 2: 生成驱动代码 (10 分钟)

```
请根据 docs/sht30_registers.md 中的规范，实现 src/drivers/sht30.c。

要求：
1. 实现 sht30.h 中声明的所有函数
2. 使用 HAL I2C 接口进行通信
3. 包含完整的 CRC-8 校验
4. 温度和湿度转换使用整数运算（避免浮点）
5. 遵循 CLAUDE.md 中的代码规范
```

**关键观察点：**
- Kiro 是否正确使用了 16-bit 命令（MSB first）？
- CRC 校验是否使用了正确的多项式 (0x31) 和初始值 (0xFF)？
- 温度转换是否用了整数运算而非浮点？
- 是否在适当位置添加了延时（测量完成需要等待）？

### Step 3: 编译并运行测试 (5 分钟)

```
请帮我编译并运行 SHT30 的单元测试，验证驱动代码是否正确。
```

Kiro 应该执行类似以下命令：
```bash
cmake -B build-host -DBUILD_HOST_TESTS=ON
cmake --build build-host
ctest --test-dir build-host --output-on-failure -R test_sht30
```

### Step 4: 修复测试失败 (5 分钟)

如果测试失败，让 Kiro 分析原因并修复：

```
测试失败了，请分析原因并修复 sht30.c 中的问题。
```

### Step 5: 追加功能 (bonus, 2 分钟)

```
请为 SHT30 驱动添加周期性测量模式的支持：
- 启动 1Hz 高精度周期测量 (命令 0x2130)
- 使用 Fetch Data (0xE000) 读取数据
- 添加 sht30_start_periodic() 和 sht30_fetch() 函数

请同时更新头文件。
```

## 参考实现要点

AI 生成的 `sht30.c` 应该包含：

1. **CRC-8 计算函数** —— 多项式 0x31，初始值 0xFF
2. **sht30_init()** —— 发送软复位命令 (0x30A2)，等待 1.5ms
3. **sht30_read()** —— 发送单次测量命令 (0x2C06)，等待 15.5ms，读取 6 字节，校验 CRC，转换温湿度
4. **温度转换** —— 使用整数运算：`T = -4500 + 17500 * raw / 65535`（单位 0.01C）
5. **湿度转换** —— 使用整数运算：`RH = 10000 * raw / 65535`（单位 0.01%）

## 讨论

- AI 生成的代码质量如何？是否需要手动调整？
- AI 是否正确处理了整数溢出问题？（17500 * 65535 超过 uint32 范围）
- 如果没有 docs/sht30_registers.md 文档，AI 能生成正确的驱动吗？
