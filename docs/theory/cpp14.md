# C++14 理论分析

C++14 是对 C++11 的修正和可用性增强：它没有改变现代 C++ 的基本方向，而是让 Lambda、
类型推导、编译期编程和所有权工具更自然。

## 11. 泛型 Lambda

Lambda 参数使用 `auto` 时，闭包类型的 `operator()` 变成函数模板，因此同一个闭包对象可接受
多种参数类型。它适合局部、短小的泛型策略，例如算法比较器、访问器和适配器。多个 `auto`
参数彼此独立推导，不要求类型相同；引用和 `const` 仍需在参数声明中明确表达。

泛型 Lambda 的约束在 C++14 中主要依赖实例化错误，接口复杂时错误信息可能不友好。若逻辑需要
公开复用、文档化或大量重载，具名函数对象或函数模板往往更清晰。

- 参考：[Lambda expressions](https://en.cppreference.com/w/cpp/language/lambda.html)
- 提案：[N3649 Generic lambdas](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2013/n3649.html)
- 书籍：《Effective Modern C++》Item 33。

## 12. 初始化捕获

初始化捕获允许闭包成员由任意表达式初始化，而不必对应现有同名局部变量。它解决了 C++11
Lambda 无法直接按值捕获只移动对象的问题：`[p = std::move(p)]` 把资源所有权转入闭包。
也可以保存预计算值、类型转换结果或引用别名。

捕获左侧名称属于闭包成员，右侧表达式在创建闭包时求值。引用初始化捕获仍然只是别名，不会延长
对象寿命。异步任务应特别检查捕获对象生命周期和线程安全。

- 参考：[Lambda capture](https://en.cppreference.com/w/cpp/language/lambda.html)
- 提案：[N3648 Init-capture](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2013/n3648.html)
- 书籍：《Effective Modern C++》Item 32。

## 13. 函数返回类型推导与 decltype(auto)

C++14 允许普通函数用 `auto` 从返回语句推导返回类型，减少模板代码中的重复。但所有可达返回
语句必须推导出兼容的同一类型，递归函数在首次递归调用前通常无法完成推导。

`decltype(auto)` 使用 `decltype` 规则，可保留引用和值类别，因此适合转发包装器和访问器。
它也更危险：`return (local);` 可能推导出局部对象引用并产生悬空。公共接口中应在“精确保留类型”
和“接口可读性”之间做取舍。

- 参考：[function return type deduction](https://en.cppreference.com/w/cpp/language/function.html#Return_type_deduction)、
  [decltype](https://en.cppreference.com/w/cpp/language/decltype.html)
- 提案：[N3638 Return type deduction](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2013/n3638.html)

## 14. 变量模板

变量模板把“按模板参数生成一个变量”直接纳入语言，常用于数学常量、类型特征值和策略配置。
相比只为暴露静态成员而创建类模板，它减少了一层 `::value` 样板。变量模板支持显式特化和偏特化。

在 C++14 中，头文件定义和链接仍需谨慎；命名空间作用域 `constexpr` 变量通常具有内部链接，
而不同设计可能产生每个翻译单元独立实体。C++17 的 inline 变量为共享实体提供了更直接方案。

- 参考：[variable template](https://en.cppreference.com/w/cpp/language/variable_template.html)
- 提案：[N3651 Variable templates](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2013/n3651.pdf)

## 15. 聚合初始化增强

聚合类型是没有复杂封装规则、可按成员顺序直接初始化的数据结构。C++14 允许聚合拥有默认成员
初始化器，使“简单数据对象 + 合理默认值”更实用。未显式提供的成员使用默认成员初始化器，
否则执行值初始化。

聚合的精确定义会随标准演进：带基类的聚合从 C++17 才支持，后续标准又调整了构造函数相关规则。
工程中不要只凭“看起来像 struct”判断，应结合目标语言版本。花括号初始化还能拒绝窄化转换，
适合配置和数据传输对象。

- 参考：[aggregate initialization](https://en.cppreference.com/w/cpp/language/aggregate_initialization.html)、
  [list initialization](https://en.cppreference.com/w/cpp/language/list_initialization.html)

## 16. std::make_unique

`make_unique` 统一了 `unique_ptr` 的创建方式：类型只写一次，资源立即进入 RAII 对象，异常安全边界
更清晰。它支持单对象和未知边界数组。工厂返回 `unique_ptr<Base>` 时，具体对象仍可由
`make_unique<Derived>` 创建并隐式移动转换。

并非所有情况都能使用 `make_unique`：需要自定义删除器、访问非公开构造函数或采用特殊分配策略时，
可能需要直接构造 `unique_ptr`。这应是有明确原因的例外。

- 参考：[std::make_unique](https://en.cppreference.com/w/cpp/memory/unique_ptr/make_unique.html)
- 提案：[N3656 make_unique](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2013/n3656.htm)
- 指南：C++ Core Guidelines `R.23`。

## 17. 二进制字面量与数字分隔符

二进制字面量用 `0b` 直接表达位结构，适合寄存器、权限位和协议掩码。数字分隔符 `'` 仅改善
可读性，不改变类型和值，可用于二进制、十进制、十六进制和浮点字面量。

可读性仍依赖单位和类型：`1'000` 并未说明是毫秒、字节还是数量。工程中应配合命名常量、
强类型单位或 `chrono` 使用，并注意大整数选择足够宽的后缀类型。

- 参考：[integer literals](https://en.cppreference.com/w/cpp/language/integer_literal.html)、
  [floating-point literals](https://en.cppreference.com/w/cpp/language/floating_literal.html)
- 提案：[N3472 Binary literals](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2012/n3472.pdf)、
  [N3499 Digit separators](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2013/n3499.html)
