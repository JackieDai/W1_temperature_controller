# W1：重新掌握 W0 温度控制器

这是一个面向 C 初学者的小型控制软件工程。它不是只演示语法，而是把需求、模块、测试和调试串起来。

## 本周验收目标

完成后，你应该能不看源码画出控制流程，并逐个解释 `temp_controller.h`、`temp_controller.c` 和测试中的每个函数。

### 控制需求

| ID | 条件 | 风扇输出 |
|---|---|---:|
| REQ-TC-001 | 温度不高于 68.0℃ | 0% |
| REQ-TC-002 | 温度达到 75.0℃，但低于 85.0℃ | 50% |
| REQ-TC-003 | 温度达到 85.0℃ | 100% |
| REQ-TC-004 | 温度处于 68.0℃～75.0℃之间 | 保持上一输出（迟滞） |
| REQ-TC-005 | 传感器值超出 -40.0℃～150.0℃ | 100% 安全输出 |

温度使用 `0.1℃` 为单位的整数表示。例如 `753` 表示 `75.3℃`。这样可以练习定宽整数，也避免在小型控制器中不必要的浮点计算。

## 目录

```text
W1_temperature_controller/
├── include/temp_controller.h   # 对外接口、类型和常量
├── src/temp_controller.c       # 控制逻辑实现
├── src/main.c                  # 数组、指针和循环的演示程序
├── tests/test_temp_controller.c# 无第三方依赖的单元测试
├── LEARNING_GUIDE.md           # 15 小时学习路线与练习
└── Makefile                    # 编译、链接、测试和调试入口
```

## 开始使用

需要 C11 编译器和 Make。在本目录执行：

```sh
make
make run
make test
```

常用命令：

```sh
make debug       # 生成带调试信息的 build/debug/controller_demo
make sanitize    # 使用 AddressSanitizer/UBSan 编译并运行测试
make clean       # 删除生成的 build 目录
```

调试示例（macOS 通常使用 LLDB）：

```sh
lldb build/debug/controller_demo
(lldb) breakpoint set --name temp_controller_update
(lldb) run
(lldb) frame variable
(lldb) next
```

## 推荐学习方式

1. 先只读本文件和头文件，把 5 条需求翻译成流程图。
2. 运行演示和测试，观察升温、降温时迟滞区的差别。
3. 逐行解释实现；遇到不懂的语法记录到 `NOTES.md`。
4. 暂时移走 `src/temp_controller.c`，只依据头文件和测试独立重写。
5. 加入你自己的边界测试，最后用 `make test` 和 `make sanitize` 验收。

不要背代码。能够回答“为什么状态要放在结构体里”“为什么更新函数接收指针”“为什么 74.9℃ 不一定对应固定输出”，才算真正掌握。

