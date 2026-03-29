# Lab 5: Bug Hunting - AI 辅助调试

> 时间：15 分钟 | 难度：中高

## 学习目标

- 让 AI 通过代码审查发现嵌入式常见 Bug
- 理解 AI 在调试中的优势和局限
- 学会用 AI 分析异常行为的根因

## 背景

项目中故意埋入了 **5 个 Bug**，它们都是嵌入式开发中的典型问题。
你的任务是让 Kiro 找到并修复它们。

## Bug 类型提示

这 5 个 Bug 分别涉及：
1. 初始化遗漏
2. 环形缓冲区索引计算错误
3. 数组访问越界
4. 输入参数缺少范围校验
5. 数据放置位置不当（RAM vs Flash）

## 练习步骤

### Step 1: 让 Kiro 全面审查代码 (5 分钟)

```
请仔细审查以下文件，找出所有可能的 Bug：
1. #src/app/main.c
2. #src/app/sensor_task.c

重点关注：
- 初始化顺序
- 数组越界和环形缓冲区
- 参数验证
- 内存使用（const 修饰符、RAM vs Flash）
- 数据类型溢出
```

### Step 2: 验证 Kiro 的发现 (5 分钟)

Kiro 应该找到以下 Bug（不要提前告诉学员具体位置）：

**Bug #1: 传感器未初始化**
- 文件: `src/app/sensor_task.c` -> `sensor_task_init()`
- 问题: 没有调用 `sht30_init()`
- 后果: 传感器从未被正确初始化，读取会返回错误

**Bug #2: 环形缓冲区取模错误**
- 文件: `src/app/sensor_task.c` -> `history_push()`
- 问题: `% (SENSOR_HISTORY_SIZE - 1)` 应该是 `% SENSOR_HISTORY_SIZE`
- 后果: 最后一个槽位永远不会被使用，且第 63 条记录会覆盖第 0 条

**Bug #3: 历史记录读取索引错误**
- 文件: `src/app/sensor_task.c` -> `sensor_task_get_history()`
- 问题: `start = s_history.head` 应该是 `start = s_history.head % SENSOR_HISTORY_SIZE`
- 后果: 当 head 超过 SENSOR_HISTORY_SIZE 时，读取位置完全错误

**Bug #4: 采样间隔无范围校验**
- 文件: `src/app/sensor_task.c` -> `sensor_task_set_interval()`
- 问题: 没有验证 interval_ms 的范围 (应该 100-60000)
- 后果: 设为 0 会导致除零错误或 CPU 100% 忙等

**Bug #5: 查找表未加 const**
- 文件: `src/app/main.c` -> `temperature_lookup[]`
- 问题: 缺少 `const` 修饰符
- 后果: 512 字节数据放在 RAM 中而非 Flash，浪费宝贵 RAM

### Step 3: 让 Kiro 修复 (5 分钟)

```
请修复你发现的所有 Bug，并解释每个修复的原因。
修复后请运行单元测试验证。
```

### 评分标准

| 找到 Bug 数量 | 评价 |
|--------------|------|
| 5/5 | 优秀 - AI 完美审查 |
| 4/5 | 良好 - 可能遗漏了微妙问题 |
| 3/5 | 一般 - 提示词需要更具体 |
| < 3  | 需改进 - 尝试分文件、更具体地提问 |

## 提示词技巧

如果 Kiro 没找到某个 Bug，尝试更具体的提问：

```
# 如果没找到环形缓冲区 Bug:
请仔细检查 history_push() 中的索引计算，当 head 增长到 63、64、65 时，
idx 的值分别是什么？是否正确？

# 如果没找到 const Bug:
请检查 main.c 中所有全局数组，哪些是只读的但没有用 const 修饰？
这在嵌入式中会导致什么问题？
```

## 讨论

- AI 对哪类 Bug 最敏感？（逻辑错误 vs 初始化遗漏 vs 内存问题）
- 哪些 Bug 只有在真实硬件上才能发现？AI 能否预判？
- 你会如何将 AI 代码审查纳入团队的开发流程？
