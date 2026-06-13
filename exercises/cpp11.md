# C++11 动手练习

每题先新建一个独立 `.cpp` 文件完成。除题目特别说明外，使用 `-std=c++11` 或对应
CMake C++11 目标编译。完整参考实现见 [答案](../docs/solutions/cpp11.md)。

## 1. 类型推导

**任务 A：观察推导结果**

补全代码，使三个 `static_assert` 通过，并让 `reference` 能修改 `value`。

```cpp
#include <type_traits>

int main() {
    const int source = 42;
    auto copy = source;
    // TODO: 声明只读引用 view

    int value = 10;
    // TODO: 声明引用 reference
    reference = 20;

    static_assert(std::is_same<decltype(copy), int>::value, "");
    static_assert(std::is_same<decltype(view), const int&>::value, "");
    static_assert(std::is_same<decltype(reference), int&>::value, "");
    return value == 20 ? 0 : 1;
}
```

**任务 B：尾置返回类型**

实现 `add(T, U)`，使 `add(1, 2.5)` 返回 `double`。禁止把返回类型固定为 `double`。

**验收**：C++11 编译通过，程序退出码为 0；能解释 `auto` 为什么去掉顶层 `const`。

## 2. 范围 for

**任务 A：原地修改**

给定 `{"modern", "cpp"}`，使用范围 for 和 `std::toupper` 将所有字符转成大写。

**任务 B：避免复制**

定义一个复制构造时递增静态计数器的 `Tracked` 类型，分别使用 `auto` 和
`const auto&` 遍历 `vector<Tracked>`，记录两次遍历产生的复制次数。

**验收**：输出包含 `MODERN CPP`；引用遍历不产生元素复制。

## 3. Lambda

**任务 A：排序谓词**

使用 Lambda 将 `{"bbb", "a", "cc"}` 按长度升序排序；长度相同则按字典序排序。

**任务 B：闭包状态**

实现 `makeCounter(int start)`，返回一个每次调用加 1 的计数器。不得使用全局变量。

**验收**：排序结果为 `a cc bbb`；从 10 开始的计数器连续返回 11、12、13。

## 4. 智能指针

**任务 A：所有权接口**

实现 `std::unique_ptr<Resource> makeResource(int id)`，以及：

- `observe(const Resource*)`：只观察对象。
- `consume(std::unique_ptr<Resource>)`：消费所有权。

验证传给 `observe` 后调用方仍拥有对象，传给 `consume` 后调用方指针为空。

**任务 B：C 资源删除器**

使用 `unique_ptr<FILE, FileCloser>` 管理 `FILE*`。删除器负责 `fclose`，不得手动关闭两次。

**任务 C：多态集合**

定义具有虚析构函数的 `Shape`，把 `Circle` 和 `Rectangle` 放入
`vector<unique_ptr<Shape>>`，通过虚函数输出类型。

**任务 D：别名 shared_ptr**

定义包含 `string content` 的 `Document`。使用 `shared_ptr` 别名构造函数创建成员视图；
释放原始 `shared_ptr<Document>` 后，成员视图仍应有效。

**任务 E：weak_ptr 缓存**

实现 `map<string, weak_ptr<Resource>>` 缓存。对象存活时返回同一实例；外部强引用全部释放后，
下一次请求创建新实例。

**任务 F：打破循环引用**

设计 `Parent` 和 `Child`：父对象拥有子对象，子对象只观察父对象。验证离开作用域后两者
析构函数都被调用。

**任务 G：shared_from_this**

定义继承 `enable_shared_from_this<Session>` 的 `Session`，通过静态工厂创建，并让成员函数安全
返回共享当前对象的 `shared_ptr`。

**分析题**

1. 为什么不能使用同一个裸指针分别构造两个 `shared_ptr`？
2. `make_shared` 与 `shared_ptr<T>{new T}` 在分配次数和 `weak_ptr` 内存释放时机上有何差异？
3. 为什么不应使用 `use_count()==1` 作为并发程序的逻辑判断？

**验收**：所有场景正常析构；缓存可过期重建；别名指针共享控制块；没有重复释放或悬空访问。

## 5. 移动语义

**任务 A：Rule of Five**

为持有动态 `int` 数组的 `Buffer` 实现析构、复制构造、复制赋值、移动构造和移动赋值。
复制必须深拷贝，移动后源对象大小为 0。

**任务 B：vector 扩容**

给 `Buffer` 的复制和移动构造分别打印日志，将三个对象加入未预留容量的 `vector`，
观察扩容时使用复制还是移动；再给移动构造添加 `noexcept` 比较结果。

**验收**：复制对象互不影响；移动不重新分配数组；无内存泄漏。

## 6. 完美转发

**任务 A：简化版 makeUnique**

```cpp
template<class T, class... Args>
std::unique_ptr<T> makeUnique(Args&&... args) {
    // TODO
}
```

使用 `std::forward` 构造一个只接受 `std::string&&` 的对象。

**任务 B：emplace 包装**

实现 `append(vector<T>&, Args&&...)`，把参数原样转发给 `emplace_back`。

**验收**：左值参数保持左值，右值参数保持右值；没有不必要复制。

## 7. constexpr 与字面量

**任务 A：编译期最大公约数**

用 C++11 允许的单条返回表达式实现递归 `constexpr gcd(int, int)`，并用
`static_assert(gcd(48, 18) == 6)` 验证。

**任务 B：容量字面量**

定义 `_MiB` 用户字面量，使 `4_MiB == 4 * 1024 * 1024`。

**验收**：两个结果都能用于 `static_assert`。

## 8. 委托与继承构造

**任务 A：消除重复**

将 `Connection()`、`Connection(string)`、`Connection(string, int)` 的初始化集中到
参数最完整的构造函数，默认主机为 `localhost`，默认端口为 `80`。

**任务 B：继承构造**

让 `AdminUser` 继承 `User(string, int)`，同时保留可用的默认构造函数。

**验收**：所有构造路径都得到完整初始化；无重复赋值函数。

## 9. enum class

**任务 A：协议状态**

定义底层类型为 `std::uint8_t` 的 `enum class Status`，包含 `ok=0`、`busy=1`、`error=2`。

**任务 B：底层值**

实现 C++11 兼容的泛型 `toUnderlying(E)`，并验证 `Status::error` 转换结果为 2。

**验收**：`Status` 不能隐式赋值给整数；两个任务均按 C++11 编译。

## 10. nullptr 与 static_assert

**任务 A：重载选择**

定义 `select(int)` 和 `select(const char*)`，分别调用 `select(0)`、`select(nullptr)`，
记录实际选择的重载。

**任务 B：模板约束**

定义 `FixedBuffer<T, N>`，要求 `N > 0` 且 `T` 至少 4 字节，否则给出清晰编译错误。

**验收**：运行输出分别为 `int` 和 `pointer`；取消 `FixedBuffer<char, 0>` 注释后编译失败。
