# C++14 动手练习

每题使用 C++14 编译。参考实现见 [答案](../docs/solutions/cpp14.md)。

## 11. 泛型 Lambda

**任务 A**：实现 `combine` Lambda，使它能计算整数加法、浮点加法和字符串拼接。

**任务 B**：实现接收任意顺序容器的 `printContainer` Lambda，按空格输出元素。

**验收**：`combine(2,3)==5`，`combine(string("a"),string("b"))=="ab"`；打印器不复制容器。

## 12. 初始化捕获

**任务 A**：创建 `unique_ptr<string>`，通过初始化捕获把它移动进 Lambda，并证明外部指针为空。

**任务 B**：给定 `base=10`、`factor=3`，在创建 Lambda 时捕获预计算的 `limit=30`；
随后修改外部变量，Lambda 输出仍应为 30。

**验收**：闭包可调用且资源只析构一次；预计算值不随外部变量变化。

## 13. 返回类型推导

**任务 A**：实现 `frontValue(vector<int>&)` 返回副本，`frontReference(vector<int>&)` 返回可修改引用。

**任务 B**：定义 `struct Holder { int value; };`，分别编写
`decltype(auto) unparenthesized(Holder& h)` 和 `decltype(auto) parenthesized(Holder& h)`，
比较 `return h.value;` 与 `return (h.value);`。

**验收**：修改引用返回值会改变容器；用 `static_assert` 验证两个函数返回类型。

## 14. 变量模板

**任务 A**：定义适用于 `float/double/long double` 的 `golden_ratio<T>`。

**任务 B**：定义 `is_pointer_value<T>`，普通类型为 `false`，指针类型偏特化为 `true`。

**验收**：结果可用于 `static_assert`；不使用运行时类型判断。

## 15. 聚合初始化

**任务 A**：定义 `ServerConfig`，端口默认 8080、超时默认 30，仅显式初始化主机名。

**任务 B**：定义包含两个 `Point` 和颜色字符串的 `Rectangle`，使用嵌套花括号初始化。

**验收**：缺省成员取得默认值；不要添加用户提供的构造函数。

## 16. make_unique

**任务 A**：定义多态 `Shape` 和 `Circle`，工厂返回 `unique_ptr<Shape>`。

**任务 B**：用 `make_unique<int[]>(5)` 创建数组并填入平方数。

**验收**：基类析构函数为虚函数；无裸 `new/delete`；数组输出 `0 1 4 9 16`。

## 17. 二进制字面量与分隔符

**任务 A**：用 `0b` 定义 read/write/execute 三个位，组合并检查 read+write 权限。

**任务 B**：用数字分隔符表达 1 MiB、2.4 GHz 和一个 16 位掩码。

**验收**：位检查使用按位运算；分隔符去掉后数值完全相同。
