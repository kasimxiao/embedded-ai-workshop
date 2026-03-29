# Lab 4: Memory Optimization - 内存优化

> 时间：20 分钟 | 难度：中高

## 学习目标

- 学会让 AI 分析嵌入式固件的内存占用
- 理解 .map 文件和 linker 输出
- 让 AI 提出并实施内存优化方案

## 背景

嵌入式系统的内存是稀缺资源。STM32F407 有 192KB RAM 和 1MB Flash，
但我们的项目预算是 RAM < 64KB, Flash < 256KB。

## 练习步骤

### Step 1: 分析模拟的 map 文件 (5 分钟)

项目提供了一个模拟的 map 文件供分析：

```
请阅读 #labs/lab4-memory-optimization/firmware.map，分析以下内容：
1. 各个 section (.text, .rodata, .data, .bss) 分别占用多少空间？
2. 最大的 10 个函数/符号是什么？
3. RAM 和 Flash 总占用是多少？是否超出预算？
```

### Step 2: 找出优化点 (5 分钟)

```
基于 map 文件分析，请列出所有可以优化的地方，按节省空间从大到小排序。
对每个优化点给出：
1. 当前占用
2. 优化方法
3. 预计节省
4. 风险评估
```

### Step 3: 实施优化 (10 分钟)

```
请实施以下优化（按优先级）：
1. 将 temperature_lookup 表加上 const 修饰，从 RAM 移到 Flash
2. 检查是否有可以用 const 修饰的全局数据
3. 检查是否有未使用的大数组或缓冲区可以缩小
4. 建议将哪些字符串移到 Flash（printf 格式串等）
```

让 Kiro 直接修改代码，然后验证：

```
优化完成后，请对比分析优化前后的内存占用变化。
```

## 模拟 map 文件说明

由于本 workshop 可能没有 ARM 交叉编译器，我们提供了一个预生成的 map 文件。
文件位于 `labs/lab4-memory-optimization/firmware.map`。

如果你安装了 ARM 工具链，也可以自己编译生成：
```bash
cmake -B build -G Ninja -DCMAKE_TOOLCHAIN_FILE=cmake/arm-toolchain.cmake
ninja -C build
# map 文件在 build/firmware.map
```

## 常见嵌入式内存优化技巧

让 AI 帮你检查以下常见问题：

| 问题 | 检查方法 |
|------|---------|
| 大数组没加 const | `grep -rn "static.*\[" src/` |
| 字符串在 RAM 中 | 检查 .data section 中的字符串 |
| 未使用的函数未被裁剪 | 检查 `-ffunction-sections` + `--gc-sections` |
| 栈空间分配过大 | 检查 FreeRTOS task stack 配置 |
| 对齐填充浪费 | 检查结构体字段排列顺序 |

## 讨论

- AI 能否发现嵌入式特有的内存问题（const, volatile, section placement）？
- map 文件分析是否准确？有没有遗漏？
- 在真实项目中，你会如何将 AI 的建议融入代码审查流程？
