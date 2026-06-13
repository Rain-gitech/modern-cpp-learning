# Modern C++ 快速学习与复习

这是一个面向“熟悉旧版 C++，希望系统迁移到现代 C++”的可运行学习项目。项目覆盖
C++11、C++14、C++17 的 25 个核心主题，每个主题都包含源码理论摘要、详细理论分析、
独立示例、动手练习、复习问题和自动化运行检查。

## 快速开始

需要 CMake 3.10+，以及支持对应标准的 MSVC、GCC 或 Clang。

```bash
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

运行单个示例：

```powershell
.\build\Debug\cpp11_04_smart_pointers.exe
.\build\Debug\cpp17_06_optional_variant_any.exe
```

单配置生成器通常不包含 `Debug` 子目录：

```bash
./build/cpp11_04_smart_pointers
```

## 三条学习路径

### 六周顺序学习

| 周次 | 内容 | 目标 |
|---|---|---|
| 1 | C++11 类型推导、范围 for、Lambda | 建立现代语法基础 |
| 2 | C++11 所有权、移动、转发、编译期能力 | 理解资源与值类别 |
| 3 | C++14 Lambda、推导、变量模板、初始化 | 掌握渐进改进 |
| 4 | C++17 结构化绑定、`if constexpr`、折叠、CTAD | 简化泛型代码 |
| 5 | C++17 `optional/variant/any`、文件系统、并行算法 | 使用现代标准库 |
| 6 | `file_stats` 综合练习 | 串联语言特性与工程验证 |

每个主题建议按以下顺序完成：

1. 阅读源码顶部的“理论摘要”。
2. 按源码中的路径阅读[详细理论手册](docs/theory/README.md)。
3. 运行示例并解释每一段输出。
4. 完成[学习手册](docs/learning-guide.md)中的两个练习。
5. 在对应练习册中编写代码：
   [C++11](exercises/cpp11.md) /
   [C++14](exercises/cpp14.md) /
   [C++17](exercises/cpp17.md)。
6. 回答复习问题，再查看独立答案：
   [C++11](docs/solutions/cpp11.md) /
   [C++14](docs/solutions/cpp14.md) /
   [C++17](docs/solutions/cpp17.md)。

### 按版本速查

- [C++11 示例](src/cpp11)：10 个基础主题。
- [C++14 示例](src/cpp14)：7 个语言改进主题。
- [C++17 示例](src/cpp17)：8 个语言与标准库主题。
- [完整知识点索引](docs/learning-guide.md)：目标、规则、练习和复习题。
- [详细理论分析](docs/theory/README.md)：语言机制、工程取舍、版本边界和延伸阅读。
- [参考书目](docs/theory/books.md)：按主题定位经典书籍章节和条目。
- [知识点练习入口](exercises/README.md)：具体题目、待完成代码和验收标准。
- [练习参考答案](docs/solutions.md)：分版本的完整关键实现。

### 按主题复习

| 主题 | 推荐示例 |
|---|---|
| 类型推导与泛型 | `cpp11/01`、`cpp11/06`、`cpp14/01`、`cpp14/03`、`cpp17/02-04` |
| 资源与所有权 | `cpp11/04-05`、`cpp14/02`、`cpp14/06` |
| 编译期能力 | `cpp11/07`、`cpp11/10`、`cpp14/04`、`cpp17/02-05` |
| 现代数据建模 | `cpp11/09`、`cpp17/01`、`cpp17/06` |
| 标准库与工程能力 | `cpp17/07-08`、`file_stats` |

## 综合练习：file_stats

`file_stats` 扫描目录并统计总文件数、总字节数以及各扩展名的文件数量和大小。

```bash
file_stats <directory> [--recursive]
```

无扩展名文件归入 `<none>`。错误退出码为：

| 退出码 | 含义 |
|---|---|
| 1 | 参数错误 |
| 2 | 路径不存在 |
| 3 | 路径不是目录 |
| 4 | 权限不足 |
| 5 | 其他 I/O 错误 |

从[分阶段练习说明](exercises/file_stats/README.md)开始；完成后再对照
[`src/file_stats`](src/file_stats) 中的参考实现。

## 构建与测试设计

- 每个示例是独立目标，并严格设置为 C++11、C++14 或 C++17。
- `CMAKE_CXX_EXTENSIONS=OFF`，避免依赖编译器私有扩展。
- CTest 对 25 个示例执行 smoke test，并对关键稳定输出做断言。
- `file_stats_tests` 使用真实临时目录覆盖递归、非递归、无扩展名和错误路径。
- GitHub Actions 在 Windows/MSVC、Linux/GCC、Linux/Clang 上构建和测试。
- 并行算法示例默认处理 10,000 个元素；传入 `--performance` 才使用 1,000,000 个元素。

## 项目结构

```text
ModernCpp/
├── src/cpp11/             C++11 独立示例
├── src/cpp14/             C++14 独立示例
├── src/cpp17/             C++17 独立示例
├── src/file_stats/        综合练习参考实现
├── tests/                 自动化测试
├── docs/theory/           详细理论分析与参考书目
├── docs/solutions/        分版本练习答案
├── exercises/file_stats/  综合练习步骤和骨架
└── .github/workflows/     跨平台 CI
```

## 学习原则

- 先判断“它解决什么问题”，再记语法。
- 明确所有权、生命周期和值类别。
- 不把“能编译”误认为“符合所属语言标准”。
- 性能结论必须来自测量。
- 参考答案用于比较设计，不是唯一正确写法。
