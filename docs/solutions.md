# 练习参考答案

本页保留快速检查方向。包含完整关键代码的分版本答案如下：

- [C++11 完整答案](solutions/cpp11.md)
- [C++14 完整答案](solutions/cpp14.md)
- [C++17 完整答案](solutions/cpp17.md)

请先从[练习入口](../exercises/README.md)完成具体题目，再查看答案。

## C++11

1. **类型推导**：用 `auto value = source` 得到副本，`auto&`/`const auto&` 保留引用；泛型加法写成
   `template<class T, class U> auto add(T a, U b) -> decltype(a + b)`。
2. **范围 for**：修改字符串应使用 `auto&`；复制观察类型按值循环会在每轮产生副本，`const auto&` 不会。
3. **Lambda**：长度排序谓词比较 `left.size()`；计数器函数按值捕获 `count = 0` 并标记 `mutable`。
4. **智能指针**：工厂返回 `std::unique_ptr<T>`；父对象拥有子对象，子对象用 `std::weak_ptr<Parent>` 观察父对象。
5. **移动语义**：复制先分配再提交以保证异常安全；移动窃取指针并清空源；移动构造标记 `noexcept`。
6. **完美转发**：工厂使用 `new T(std::forward<Args>(args)...)`；包装器调用
   `container.emplace_back(std::forward<Args>(args)...)`。
7. **constexpr**：欧几里得算法在 C++11 可递归实现；`operator"" _MiB` 返回 `value * 1024 * 1024`。
8. **构造函数**：让短构造函数委托给参数最完整的构造函数；自定义构造存在时显式写 `Derived() = default`。
9. **enum class**：指定 `: std::uint8_t`；底层值通过 `std::underlying_type<E>::type` 和 `static_cast` 获得。
10. **nullptr/static_assert**：`func(0)` 选择整数重载，`func(nullptr)` 选择指针重载；模板内断言 `sizeof(T) >= 4`。

## C++14

11. **泛型 Lambda**：`[](const auto& a, const auto& b) { return a + b; }`；打印器对容器使用 `const auto&`。
12. **初始化捕获**：使用 `[resource = std::move(pointer)]`；预计算值使用 `[limit = base * factor]`。
13. **返回推导**：返回引用显式写 `auto&`；`decltype(auto)` 中 `return x` 遵循声明类型，`return (x)` 按左值表达式推导引用。
14. **变量模板**：`template<class T> constexpr T golden_ratio = T(1.618...)`；指针特化可用偏特化辅助类或变量模板偏特化。
15. **聚合初始化**：默认成员初始化器提供缺省值；嵌套对象按成员顺序使用嵌套花括号。
16. **make_unique**：多态工厂返回 `std::unique_ptr<Base>`；数组对象通过 `auto data = std::make_unique<T[]>(size)` 管理。
17. **字面量**：权限位使用 `0b001/010/100`；大数字可写为 `1'048'576`，类型和单位仍应单独表达。

## C++17

18. **结构化绑定**：遍历 map 修改值使用 `for (auto& [key, value] : map)`；tuple 可直接 `auto [status, value, message] = result`。
19. **if constexpr**：用类型特征分支；同一函数模板中只实例化适用操作，可替代简单 SFINAE 重载。
20. **折叠表达式**：最小值可把参数逐个与当前值比较；调用列表可写 `(functions(), ...)`。
21. **CTAD**：构造参数不能自然表达模板参数时写 `Wrapper(T) -> Wrapper<T>`；花括号优先考虑 `initializer_list`。
22. **inline 变量**：头文件中写 `inline constexpr auto name = value`；模板静态成员可在类内声明为 `inline static`。
23. **类型工具**：解析失败返回 `std::nullopt`；形状使用 `variant<Circle, Rectangle>` 并通过 `std::visit` 分派。
24. **filesystem**：遍历时筛选 `entry.is_regular_file()` 和 `.extension() == ".cpp"`；总大小累加 `entry.file_size()`。
25. **并行算法**：对多个规模重复测量；不要在并行回调中写共享总和，改用 `std::transform_reduce`。

## 复习问题检查要点

- 能说明特性解决的问题，而不只复述语法。
- 能指出对象所有权、引用生命周期和值类别。
- 能区分语言版本边界，例如聚合基类属于 C++17。
- 能解释何时不该使用某个现代工具。
- 能用编译、测试或基准数据验证结论。
