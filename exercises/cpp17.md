# C++17 动手练习

每题使用 C++17 编译。参考实现见 [答案](../docs/solutions/cpp17.md)。

## 18. 结构化绑定

**任务 A**：遍历 `map<string,int>`，将所有 value 加 1，不复制键值对。

**任务 B**：编写返回 `tuple<bool,int,string>` 的解析函数，并用结构化绑定接收结果。

**验收**：map 原对象被修改；解析结果三个字段均可直接使用。

## 19. if constexpr

**任务 A**：实现 `describe(T)`：整数返回 `"integer"`，浮点返回 `"floating"`，
字符串返回 `"string"`，其他类型返回 `"other"`。

**任务 B**：实现 `valueOf(T)`，传入指针时返回解引用值，传入普通值时直接返回。

**验收**：只有适用分支被实例化；不使用运行时 `typeid`。

## 20. 折叠表达式

**任务 A**：实现 `sum(Args...)`，空参数返回 0。

**任务 B**：实现 `all(Args...)` 和 `callAll(Functions...)`，后者按参数顺序调用所有函数。

**验收**：`sum()==0`、`sum(1,2,3)==6`、`all()==true`；调用顺序稳定。

## 21. CTAD

**任务 A**：定义 `Box<T>`，让 `Box box(42)` 自动得到 `Box<int>`。

**任务 B**：定义保存迭代器区间的 `Range<Iterator>`，添加推导指引，使
`Range range(values.begin(), values.end())` 可用。

**验收**：不在变量声明处显式写模板实参；用 `static_assert` 验证推导类型。

## 22. inline 变量

**任务 A**：在头文件中定义 `inline constexpr int max_connections = 128`，从两个 `.cpp` 引用。

**任务 B**：定义 `template<class T> struct Counter`，包含 `inline static size_t value`。

**验收**：两个翻译单元链接成功；同一类型的计数器共享状态，不同类型互不影响。

## 23. optional、variant、any

**任务 A**：实现 `optional<int> parseInt(string_view)`，非法字符或越界时返回 `nullopt`。

**任务 B**：用 `variant<Circle, Rectangle>` 表示形状，通过 `visit` 计算面积。

**思考题**：如果类型集合由插件在运行时决定，为什么 `any` 可能比 `variant` 合适？

**验收**：不使用 `-1` 作为失败哨兵；访问器覆盖 variant 的全部类型。

## 24. filesystem

**任务 A**：列出给定目录直属的全部 `.cpp` 普通文件，并按路径排序。

**任务 B**：递归计算普通文件总字节数，使用 `error_code` 报告失败而不是中断整个进程。

**验收**：目录顺序不影响输出；符号链接和权限错误有明确策略。

## 25. 并行算法

**任务 A**：分别用 `seq` 和 `par` 对相同随机数据排序，确认结果相等并打印耗时。

**任务 B**：使用 `transform_reduce` 计算整数平方和，不在并行回调中写共享变量。

**验收**：每次基准使用相同输入副本；平方与总和使用足够宽的整数类型；不声称并行一定更快。
