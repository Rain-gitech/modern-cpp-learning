# C++17 理论分析

C++17 进一步减少模板样板，并把“可能缺失的值、封闭联合类型、文件系统、并行算法”等常见需求
纳入标准库。

## 18. 结构化绑定

结构化绑定为复合对象的组成部分创建局部名字，可解包数组、`pair`、`tuple` 和满足协议的类类型。
声明中的 `auto`、`auto&`、`const auto&` 控制底层绑定对象是副本还是引用。遍历 map 时，
`for (auto& [key, value] : map)` 可以修改 value，但 key 通常是 `const`。

绑定名的标准模型比“语法糖引用”更细致：编译器会创建隐藏对象，再根据数组、tuple 协议或数据成员
完成绑定。需要判断生命周期和复制成本时，不应只看表面语法。

- 参考：[structured binding](https://en.cppreference.com/w/cpp/language/structured_binding.html)
- 提案：[P0217R3 Structured Bindings](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2016/p0217r3.html)

## 19. if constexpr

`if constexpr` 在模板实例化期间选择分支。对当前模板实参未选择的分支不会实例化，因此一个函数
模板可以直接表达不同类型的合法操作，替代部分 SFINAE 重载。条件必须是编译期可求值的布尔表达式。

“丢弃分支”并非可以写任意文本：代码仍需通过语法解析，且不依赖模板参数的错误可能在模板定义时
立即诊断。复杂接口约束和重载集合仍可能需要 SFINAE、tag dispatch 或后续标准的 concepts。

- 参考：[if statement / constexpr if](https://en.cppreference.com/w/cpp/language/if.html)
- 提案：[P0292R2 constexpr if](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2016/p0292r2.html)

## 20. 折叠表达式

折叠表达式用一个运算符归约参数包，替代递归模板或初始化列表技巧。四种形式由一元/二元以及
左折叠/右折叠组成。对于加法、逻辑与、逗号等运算，应明确空参数包是否有单位元；二元折叠可显式
提供初始值。

运算方向在减法、除法、赋值和流操作中会改变含义。折叠只简化展开语法，不保证运算满足结合律，
也不会自动解决溢出、短路副作用或求值顺序设计问题。

- 参考：[fold expressions](https://en.cppreference.com/w/cpp/language/fold.html)
- 提案：[N4295 Folding expressions](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2014/n4295.html)

## 21. 类模板参数推导（CTAD）

CTAD 让类模板像函数模板一样从构造参数推导模板实参。编译器可从构造函数生成隐式推导候选，
也可以通过 deduction guide 明确“参数类型应映射成什么类模板实参”。推导指引只参与推导，
它不是普通函数，也不生成运行时代码。

花括号初始化和 `initializer_list` 可能产生与圆括号不同的候选。若推导结果影响所有权、精度或
容器元素类型，应使用 `static_assert` 或显式模板参数确认意图。

- 参考：[class template argument deduction](https://en.cppreference.com/w/cpp/language/class_template_argument_deduction.html)
- 提案：[P0091R3 Template argument deduction for class templates](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2016/p0091r3.html)

## 22. inline 变量

传统 `inline` 函数允许多个翻译单元包含等价定义并指向同一实体。C++17 把相同 ODR 规则扩展到
变量，使头文件可以直接定义共享常量、类静态成员和模板相关状态。它解决的是链接和定义规则，
不是“让变量访问更快”。

多个定义必须等价，动态初始化和线程安全问题也不会因 `inline` 自动消失。不可变配置优先使用
`inline constexpr`；可变全局状态仍应谨慎。

- 参考：[inline specifier](https://en.cppreference.com/w/cpp/language/inline.html)
- 提案：[P0386R2 Inline variables](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2016/p0386r2.pdf)

## 23. optional、variant 与 any

三者解决不同的数据建模问题。`optional<T>` 表示一个已知类型的值可能不存在；`variant<Ts...>`
表示值恰好属于一个封闭类型集合；`any` 可在运行时保存任意可复制类型。静态信息越多，编译器越能
检查完整性，因此通常优先 `optional` 和 `variant`。

`variant` 访问器适合把分派逻辑集中处理，并可借助重载集合保证覆盖全部类型。`any` 适合插件元数据、
异构属性袋等开放场景，但类型错误只能在运行时发现。不要用这些类型掩盖本应明确的数据模型。

- 参考：[optional](https://en.cppreference.com/w/cpp/utility/optional.html)、
  [variant](https://en.cppreference.com/w/cpp/utility/variant.html)、
  [any](https://en.cppreference.com/w/cpp/utility/any.html)

## 24. filesystem

`std::filesystem::path` 表示平台路径语义，而不是普通字符串。路径拼接、文件名、扩展名和根目录
分析应通过 path API 完成。目录迭代器是输入迭代器，枚举顺序未指定；需要稳定输出时必须显式排序。

文件系统是外部可变状态：`exists()` 成功后对象仍可能被删除，权限也可能变化。一次操作失败不应
默认终止整个批处理。异常重载适合“失败即无法继续”的流程，`error_code` 重载适合工具程序逐项处理
和汇总错误。

- 参考：[filesystem library](https://en.cppreference.com/w/cpp/filesystem.html)
- 提案：[N4100 File System TS](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2014/n4100.pdf)

## 25. 并行算法与执行策略

执行策略把算法的“允许如何执行”交给实现：`seq` 顺序执行，`par` 可跨线程并行，`par_unseq`
还允许交错和向量化。算法是否真的并行、线程数量和调度方式由实现决定。回调必须避免数据竞争，
并且不能依赖调用顺序。

并行不是免费优化：数据量、算法复杂度、内存带宽、任务粒度和运行库都会影响结果。基准测试必须
使用相同输入、足够多次重复，并防止整数溢出。归约问题优先使用 `reduce/transform_reduce`，
不要在回调中写共享累加器。

- 参考：[execution policy](https://en.cppreference.com/w/cpp/algorithm/execution_policy_tag.html)、
  [transform_reduce](https://en.cppreference.com/w/cpp/algorithm/transform_reduce.html)
- 提案：[N4104 Parallel algorithms](https://www.open-std.org/jtc1/sc22/wg21/docs/papers/2014/n4104.html)
- 书籍：《C++ Concurrency in Action》第 2 版。
