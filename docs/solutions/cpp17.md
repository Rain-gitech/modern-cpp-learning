# C++17 练习参考答案

## 18. 结构化绑定

### 题目复述

- **任务 A**：使用结构化绑定遍历 `map<string,int>`，将每个 value 加 1，且不复制键值对。
- **任务 B**：编写返回 `tuple<bool,int,string>` 的解析函数，并用结构化绑定接收结果。
- **验收**：原 map 被修改，解析结果三个字段均可直接使用。

### 参考实现

```cpp
for (auto& [name, score] : scores) {
    ++score;
}

const auto [ok, value, message] = parse("42");
```

## 19. if constexpr

### 题目复述

- **任务 A**：实现按整数、浮点、字符串和其他类型返回描述文本的 `describe(T)`。
- **任务 B**：实现 `valueOf(T)`，指针返回解引用值，普通值直接返回。
- **验收**：只实例化适用分支，不使用运行时 `typeid`。

### 参考实现

```cpp
template<class T>
std::string describe(const T&) {
    if constexpr (std::is_integral_v<T>) return "integer";
    else if constexpr (std::is_floating_point_v<T>) return "floating";
    else if constexpr (std::is_same_v<T, std::string>) return "string";
    else return "other";
}

template<class T>
decltype(auto) valueOf(T&& value) {
    using Raw = std::remove_reference_t<T>;
    if constexpr (std::is_pointer_v<Raw>) return *value;
    else return std::forward<T>(value);
}
```

## 20. 折叠表达式

### 题目复述

- **任务 A**：实现支持空参数包的 `sum(Args...)`，空参数返回 0。
- **任务 B**：实现逻辑合取 `all(Args...)` 和按顺序调用函数的 `callAll(Functions...)`。
- **验收**：`sum()==0`、`sum(1,2,3)==6`、`all()==true`，函数调用顺序稳定。

### 参考实现

```cpp
template<class... Args>
auto sum(Args... args) {
    return (0 + ... + args);
}

template<class... Args>
bool all(Args... args) {
    return (... && args);
}

template<class... Functions>
void callAll(Functions&&... functions) {
    (std::forward<Functions>(functions)(), ...);
}
```

## 21. CTAD

### 题目复述

- **任务 A**：定义 `Box<T>`，使 `Box box(42)` 自动推导为 `Box<int>`。
- **任务 B**：定义 `Range<Iterator>` 及推导指引，使迭代器区间可直接构造。
- **验收**：变量声明不显式写模板实参，并用 `static_assert` 验证推导类型。

### 参考实现

```cpp
template<class T>
struct Box {
    explicit Box(T value) : value(std::move(value)) {}
    T value;
};
template<class T>
Box(T) -> Box<T>;

template<class Iterator>
struct Range {
    Range(Iterator first, Iterator last) : first(first), last(last) {}
    Iterator first;
    Iterator last;
};
template<class Iterator>
Range(Iterator, Iterator) -> Range<Iterator>;
```

## 22. inline 变量

### 题目复述

- **任务 A**：在头文件定义 `inline constexpr max_connections`，并从两个翻译单元引用。
- **任务 B**：定义含 `inline static size_t value` 的类模板 `Counter<T>`。
- **验收**：多翻译单元链接成功；相同模板实参共享状态，不同实参状态独立。

### 参考实现

```cpp
// limits.h
inline constexpr int max_connections = 128;

template<class T>
struct Counter {
    inline static std::size_t value = 0;
};
```

`Counter<int>::value` 与 `Counter<double>::value` 是两个独立实体。

## 23. optional 与 variant

### 题目复述

- **任务 A**：实现 `optional<int> parseInt(string_view)`，非法输入或越界时返回 `nullopt`。
- **任务 B**：使用 `variant<Circle,Rectangle>` 表示形状，并通过 `visit` 计算面积。
- **思考题**：类型集合由运行时插件决定时，为什么 `any` 可能比 `variant` 合适？
- **验收**：不使用失败哨兵值，访问器覆盖 variant 中全部类型。

### 参考实现

```cpp
std::optional<int> parseInt(std::string_view text) {
    int value = 0;
    const auto* first = text.data();
    const auto* last = first + text.size();
    const auto result = std::from_chars(first, last, value);
    if (result.ec != std::errc{} || result.ptr != last) return std::nullopt;
    return value;
}

struct Circle { double radius; };
struct Rectangle { double width; double height; };
using Shape = std::variant<Circle, Rectangle>;

double area(const Shape& shape) {
    return std::visit([](const auto& value) {
        using T = std::decay_t<decltype(value)>;
        if constexpr (std::is_same_v<T, Circle>)
            return 3.1415926 * value.radius * value.radius;
        else
            return value.width * value.height;
    }, shape);
}
```

## 24. filesystem

### 题目复述

- **任务 A**：列出目录直属的所有 `.cpp` 普通文件，并按路径排序。
- **任务 B**：递归计算普通文件总字节数，使用 `error_code` 报告失败。
- **验收**：输出不依赖目录枚举顺序，对符号链接和权限错误有明确策略。

### 参考实现

```cpp
std::vector<std::filesystem::path> cppFiles(const std::filesystem::path& root) {
    std::vector<std::filesystem::path> result;
    std::error_code error;
    for (std::filesystem::directory_iterator it{root, error}, end;
         !error && it != end; it.increment(error)) {
        if (it->is_regular_file(error) && it->path().extension() == ".cpp")
            result.push_back(it->path());
    }
    if (error) throw std::system_error(error);
    std::sort(result.begin(), result.end());
    return result;
}
```

递归统计时替换为 `recursive_directory_iterator`，每次 `file_size(error)` 后检查错误码。

## 25. 并行算法

### 题目复述

- **任务 A**：使用 `seq` 和 `par` 对相同随机数据排序，验证结果一致并打印耗时。
- **任务 B**：使用 `transform_reduce` 计算平方和，不在并行回调中写共享变量。
- **验收**：基准输入一致，计算使用足够宽的整数类型，不预设并行一定更快。

### 参考实现

```cpp
auto sequential = input;
auto parallel = input;
std::sort(std::execution::seq, sequential.begin(), sequential.end());
std::sort(std::execution::par, parallel.begin(), parallel.end());
assert(sequential == parallel);

const long long square_sum = std::transform_reduce(
    std::execution::par, input.begin(), input.end(), 0LL,
    std::plus<long long>{},
    [](int value) { return static_cast<long long>(value) * value; });
```
