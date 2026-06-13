# 参考书目与阅读路线

章节编号可能随版次或译本变化，优先按书中的章节标题或条目编号定位。

## 核心书目

### 《Effective Modern C++》Scott Meyers

适合已经掌握旧版 C++ 的工程师。推荐重点：

- Items 1–6：模板类型推导、`auto`、`decltype`。
- Item 8：优先使用 `nullptr`。
- Item 15：尽可能使用 `constexpr`。
- Items 18–22：`unique_ptr`、`shared_ptr`、`weak_ptr`。
- Items 23–30：移动语义、完美转发、转发引用。
- Items 31–34：Lambda 捕获、初始化捕获、泛型 Lambda。

### 《C++ Primer》第 5 版

适合补齐语言基础和标准库模型：

- 第 10 章“泛型算法”：Lambda 与算法组合。
- 第 12 章“动态内存”：智能指针和资源生命周期。
- 第 13 章“拷贝控制”：Rule of Five、移动操作。
- 第 16 章“模板与泛型编程”：类型推导、参数包和转发。
- 第 19 章“特殊工具与技术”：枚举、运行时类型等专题。

### 《A Tour of C++》Bjarne Stroustrup

适合快速建立现代 C++ 全局图景。重点阅读资源管理、模板、并发和标准库章节。不同版次覆盖的
标准不同：第 2 版侧重 C++17，第 3 版已经扩展到 C++20。

### 《C++ Templates: The Complete Guide》第 2 版

适合深入理解模板实参推导、引用折叠、SFINAE、可变参数模板和编译期编程。建议在完成本项目
的完美转发、`if constexpr`、折叠表达式和 CTAD 后阅读。

### 《C++ Concurrency in Action》第 2 版

并行算法只解决算法执行策略问题，不替代并发基础。需要理解内存模型、数据竞争、原子操作和
线程同步时阅读此书。

## 在线权威入口

- [cppreference C++ language](https://en.cppreference.com/w/cpp/language.html)
- [cppreference standard library](https://en.cppreference.com/w/cpp/standard_library.html)
- [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines)
- [WG21 papers](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/)
- [C++ compiler support](https://en.cppreference.com/w/cpp/compiler_support.html)
