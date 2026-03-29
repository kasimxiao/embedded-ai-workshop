# Lab 3: Protocol Implementation - 通信协议实现

> 时间：25 分钟 | 难度：中等

## 学习目标

- 让 AI 实现自定义通信协议的编解码
- 体验 AI 处理状态机 + CRC 的能力
- 用 Host 端测试验证协议正确性

## 任务

`src/protocol/can_protocol.c` 中有两个 TODO 函数需要实现：
- `proto_build_sensor_data()` —— 构建周期性传感器数据帧
- `proto_parse_sensor_data()` —— 解析周期性传感器数据帧

## 练习步骤

### Step 1: 让 Kiro 理解协议 (3 分钟)

```
请阅读以下文件：
1. #docs/can_protocol_spec.md - CAN 协议规范
2. #src/protocol/can_protocol.c - 当前代码（有 TODO）
3. #include/protocol/can_protocol.h - 接口定义
4. #tests/test_protocol.c - 需要通过的测试

重点关注 "Periodic Data Message" 部分的帧格式。
```

### Step 2: 实现协议函数 (10 分钟)

```
请实现 src/protocol/can_protocol.c 中标记为 TODO 的两个函数：
1. proto_build_sensor_data() - 构建传感器数据 CAN 帧
2. proto_parse_sensor_data() - 解析传感器数据 CAN 帧

要求：
- 严格按照 docs/can_protocol_spec.md 中 "Periodic Data Message" 的格式
- 大端序存储多字节字段
- 包含 CRC-8 校验（使用已实现的 proto_calc_crc8）
- 解析时验证 CRC
```

### Step 3: 运行测试 (5 分钟)

```
请编译并运行协议单元测试。
```

应该看到之前 SKIP 的两个测试现在通过了：
```
=== CAN Protocol Tests ===
  [RUN ] proto_build_sensor_data: basic build
  [PASS] proto_build_sensor_data: basic build
  [RUN ] proto_build_sensor_data + proto_parse_sensor_data: round-trip
  [PASS] proto_build_sensor_data + proto_parse_sensor_data: round-trip
```

### Step 3: 让 Kiro 补充更多测试 (5 分钟)

```
请为协议添加以下边界测试用例：
1. 温度为负值 (-1000 即 -10.00C) 的编解码
2. 序列号溢出 (255 -> 0) 的处理
3. CRC 错误检测（篡改一个字节后解析应返回错误）
4. DLC 不等于 8 的帧应被拒绝
```

### Step 4 (Bonus): 实现命令处理 (bonus)

```
请实现 proto_process_frame() 函数，处理以下命令：
- CMD_READ_SENSOR: 返回最新传感器数据
- CMD_SET_INTERVAL: 设置采样间隔
- CMD_READ_INFO: 返回设备信息

每个命令构建对应的 RSP 帧并通过 CAN 发送。
```

## 关键观察点

1. **大端序处理** —— AI 是否正确实现了 `(temp >> 8) & 0xFF` 和 `temp & 0xFF`？
2. **有符号数** —— int16_t 的温度在编码/解码时是否正确处理了符号？
3. **CRC 范围** —— CRC 是否只计算了 Byte 0-6（不包含 CRC 本身）？
4. **错误处理** —— 解析时是否检查了 DLC 和 CRC？

## 讨论

- 对比手写协议代码和 AI 生成代码的时间差异
- AI 是否会遗漏边界条件？哪些需要人工审查？
- 如果协议规范有歧义，AI 会如何处理？
