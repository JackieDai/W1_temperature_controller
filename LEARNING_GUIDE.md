# W1 学习指南（15 小时）

## 周二：类型、枚举和结构体（2 小时）

- 阅读 `include/temp_controller.h`。
- 找出 `int16_t`、`uint8_t`、`bool`、枚举和结构体。
- 手写一张表：每个类型表示什么、取值范围是什么。
- 修改 `main.c` 中的温度序列，运行并观察结果。

完成标准：能解释为什么风扇档位使用枚举，而不是散落的数字。

## 周三：数组、指针和模块边界（2 小时）

- 阅读 `src/main.c`，解释数组、数组长度和 `&controller`。
- 对照 `.h` 与 `.c`：头文件声明“别人可以调用什么”，源文件实现“具体怎么做”。
- 在 `temp_controller_update` 设置断点，查看 `controller->fan`。

完成标准：能解释 `controller->fan` 与 `(*controller).fan` 等价。

## 周四：编译、链接和 Make（2 小时）

- 执行 `make clean && make`，阅读每一条编译命令。
- 手动分两步执行：

```sh
cc -std=c11 -Iinclude -c src/temp_controller.c -o /tmp/temp_controller.o
cc -std=c11 -Iinclude -c src/main.c -o /tmp/main.o
cc /tmp/temp_controller.o /tmp/main.o -o /tmp/controller_demo
```

- 故意把函数名拼错一次，区分编译错误和链接错误，然后恢复。

完成标准：能说明预处理、编译、链接分别解决什么问题。

## 周五：复盘（1 小时）

在 `NOTES.md` 回答：

1. 迟滞为什么能避免风扇在阈值附近频繁切换？
2. `const TempController *` 为什么可以读取但不能修改控制器？
3. 无效传感器为什么选择 100% 而不是 0%？
4. 本周遇到的一个编译或调试错误是什么？

## 周六：脱离实现重写（5 小时）

1. 只保留头文件和测试可见，独立重写 `src/temp_controller.c`。
2. 先实现初始化，再实现输入校验，最后实现三档输出。
3. 每完成一条需求就运行 `make test`。
4. 给每个失败测试写下“期望、实际、原因、修改”。

额外练习：把满速阈值改成配置项，并新增“配置非法”的初始化返回值。先写测试，再改实现。

## 周日：测试和验收（3 小时）

- 补充至少 3 个测试：正常、边界、故障各一个。
- 执行 `make test` 与 `make sanitize`。
- 不看源码，口述每个状态转换。
- 用 5 分钟说明需求 ID 如何对应测试。

## 自测问题

- `static` 函数为什么只在当前 `.c` 文件可见？
- 初始化后为什么默认关闭风扇？
- 从 90℃ 降到 74℃ 时输出是什么？从 60℃ 升到 74℃ 呢？为什么不同？
- `sizeof(temperatures) / sizeof(temperatures[0])` 得到什么？
- 如果把控制器指针传成 `NULL`，接口应如何表现？

