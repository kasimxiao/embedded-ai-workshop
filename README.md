# Embedded AI Programming Workshop

# 嵌入式 AI 编程工具实战 Workshop

> 用 2 小时学会在嵌入式开发中高效使用 Kiro 等 AI 编程工具

---

## Workshop 概述

本 Workshop 以一个真实的 **STM32 智能传感器网关** 项目为载体，通过 5 个递进式 Lab，
让嵌入式开发人员亲手体验 AI 编程工具如何加速日常开发工作。

**你将学到：**
- 如何配置项目上下文让 AI 理解你的嵌入式项目
- 让 AI 根据 Datasheet 生成外设驱动代码
- 用 AI 实现通信协议解析（状态机 + CRC）
- 让 AI 分析 map 文件并优化内存占用
- 用 AI 辅助定位和修复嵌入式常见 Bug

**不需要真实硬件！** 所有练习都可以在 PC 上通过 Host 端编译和单元测试完成。

---

## 前置准备

### 必装工具
```bash
# 1. Kiro AI IDE (访问 https://kiro.ai 下载安装)

# 2. 本机 C 编译器（用于 host 端单元测试）
# macOS:
xcode-select --install
# Ubuntu:
sudo apt install build-essential

# 3. CMake + Ninja
# macOS:
brew install cmake ninja
# Ubuntu:
sudo apt install cmake ninja-build

# 4. (可选) ARM 交叉编译工具链 - 没有也不影响 Lab 练习
# macOS:
brew install --cask gcc-arm-embedded
# Ubuntu:
sudo apt install gcc-arm-none-eabi
```

### 验证环境
```bash
gcc --version         # 确认 C 编译器可用
cmake --version       # 确认 CMake 可用
```

---

## 课程大纲 (约 2 小时)

| 时间 | Lab | 内容 | 核心技能 |
|------|-----|------|----------|
| 15min | 开场 | AI 编程工具在嵌入式中的定位 | 认知建立 |
| 20min | Lab 1 | 项目上下文配置 & 首次对话 | 项目上下文配置 |
| 25min | Lab 2 | 根据 Datasheet 生成 SHT30 驱动 | AI 驱动代码生成 |
| 25min | Lab 3 | 实现 CAN 通信协议解析 | 协议状态机 + Host 测试 |
| 20min | Lab 4 | 分析 map 文件优化内存 | 内存分析与优化 |
| 15min | Lab 5 | 定位并修复隐藏 Bug | AI 辅助调试 |

---

## 快速开始

```bash
# 克隆项目
cd embedded-ai-workshop

# 编译 host 端测试（验证环境正常）
cmake -B build-host -DBUILD_HOST_TESTS=ON
cmake --build build-host
ctest --test-dir build-host --output-on-failure

# 用 Kiro 打开项目，开始 Lab 1
```

---

## Lab 详细说明

### Lab 1: Hello Kiro - 项目上下文配置
**目标：** 学会配置项目上下文，让 AI 理解嵌入式项目的约束和规范

进入 `labs/lab1-hello-kiro/` 查看详细指引。

核心练习：
1. 了解如何为嵌入式项目提供上下文
2. 向 Kiro 提问，验证它是否理解硬件平台
3. 让 Kiro 解释现有的 HAL 层代码结构

### Lab 2: Datasheet to Driver - AI 驱动代码生成
**目标：** 提供 Datasheet 摘录，让 AI 生成完整的传感器驱动

进入 `labs/lab2-driver-generation/` 查看详细指引。

核心练习：
1. 查看 docs/sht30_registers.md 中的寄存器定义
2. 让 Kiro 生成 SHT30 I2C 驱动（含 CRC 校验）
3. 运行 host 端单元测试验证

### Lab 3: Protocol Implementation - 通信协议实现
**目标：** 让 AI 实现自定义 CAN 协议的解析和封装

进入 `labs/lab3-protocol-parsing/` 查看详细指引。

核心练习：
1. 查看 docs/can_protocol_spec.md 中的协议规范
2. 让 Kiro 实现协议解析状态机
3. 让 Kiro 编写单元测试并运行

### Lab 4: Memory Optimization - 内存优化
**目标：** 让 AI 分析固件的内存占用并提出优化方案

进入 `labs/lab4-memory-optimization/` 查看详细指引。

核心练习：
1. 查看模拟的 map 文件
2. 让 Kiro 分析各 section 的内存占用
3. 让 Kiro 提出并实施优化方案

### Lab 5: Bug Hunting - AI 辅助调试
**目标：** 让 AI 帮你找到代码中的隐藏 Bug

进入 `labs/lab5-debugging/` 查看详细指引。

核心练习：
1. 项目中有 5 个故意埋入的 Bug
2. 让 Kiro 审查代码并找出问题
3. 让 Kiro 修复并验证

---

## 给讲师的建议

1. **先演示再动手：** 每个 Lab 先用 5 分钟演示，再让学员自己操作
2. **鼓励探索：** 学员可能会用不同的提示词，这很好——展示 AI 的灵活性
3. **强调上下文配置：** 这是嵌入式项目中使用 AI 的第一步，也是最关键的一步
4. **对比效果：** 可以让学员先手写一部分，再用 AI 生成，直观感受效率差异
5. **讨论局限性：** 每个 Lab 后讨论 AI 做得好和不够好的地方

---

## 项目结构

```
embedded-ai-workshop/
├── PROJECT_CONTEXT.md           # AI 项目上下文配置（核心！）
├── README.md                    # 本文件
├── CMakeLists.txt               # 顶层构建配置
├── cmake/
│   └── arm-toolchain.cmake      # ARM 交叉编译工具链
├── src/
│   ├── hal/                     # 硬件抽象层
│   │   ├── hal_gpio.c
│   │   ├── hal_uart.c
│   │   ├── hal_spi.c
│   │   ├── hal_i2c.c
│   │   └── hal_can.c
│   ├── drivers/                 # 设备驱动
│   │   └── w25q128.c            # 外部 Flash 驱动（已实现）
│   ├── app/                     # 应用逻辑
│   │   ├── sensor_task.c
│   │   └── main.c
│   └── protocol/                # 通信协议
│       └── can_protocol.c
├── include/                     # 头文件
│   ├── hal/
│   ├── drivers/
│   ├── app/
│   └── protocol/
├── tests/                       # Host 端单元测试
│   ├── test_main.c
│   ├── test_protocol.c
│   └── test_sht30.c
├── docs/                        # 硬件文档摘录
│   ├── sht30_registers.md
│   ├── w25q128_commands.md
│   └── can_protocol_spec.md
├── labs/                        # Workshop 练习
│   ├── lab1-hello-kiro/
│   ├── lab2-driver-generation/
│   ├── lab3-protocol-parsing/
│   ├── lab4-memory-optimization/
│   └── lab5-debugging/
└── scripts/
    └── analyze_map.py           # map 文件分析脚本
```
