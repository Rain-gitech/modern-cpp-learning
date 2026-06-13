# C++14 练习参考答案

## 11. 泛型 Lambda

### 题目复述

- **任务 A**：实现可处理整数、浮点和字符串的泛型 `combine` Lambda。
- **任务 B**：实现按空格输出任意顺序容器的 `printContainer` Lambda。
- **验收**：数值和字符串组合结果正确，打印器通过常量引用避免复制容器。

### 参考实现

```cpp
const auto combine = [](const auto& left, const auto& right) {
    return left + right;
};

const auto printContainer = [](const auto& container) {
    for (const auto& item : container) {
        std::cout << item << ' ';
    }
    std::cout << '\n';
};
```

## 12. 初始化捕获

### 题目复述

- **任务 A**：把 `unique_ptr<string>` 移动捕获进 Lambda，并证明外部指针已为空。
- **任务 B**：在创建 Lambda 时捕获预计算值 `limit=base*factor`，之后修改外部变量不影响结果。
- **验收**：资源只析构一次，预计算值稳定为 30。

### 参考实现

```cpp
auto resource = std::make_unique<std::string>("owned");
auto task = [owned = std::move(resource)] {
    std::cout << *owned << '\n';
};

int base = 10;
int factor = 3;
auto limitPrinter = [limit = base * factor] {
    std::cout << limit << '\n';
};
```

## 13. 返回类型推导

### 题目复述

- **任务 A**：分别实现返回副本的 `frontValue` 和返回可修改引用的 `frontReference`。
- **任务 B**：通过 `Holder::value` 比较 `return h.value` 与 `return (h.value)` 的推导结果。
- **验收**：引用返回值可以修改容器，并用 `static_assert` 验证值返回与引用返回类型。

### 参考实现

```cpp
auto frontValue(std::vector<int>& values) {
    return values.front();
}

auto& frontReference(std::vector<int>& values) {
    return values.front();
}

struct Holder { int value; };
decltype(auto) unparenthesized(Holder& holder) { return holder.value; }
decltype(auto) parenthesized(Holder& holder) { return (holder.value); }
```

前者返回 `int`，后者返回 `int&`。未加括号的成员访问遵循成员声明类型，加括号后按
左值表达式推导引用。

## 14. 变量模板

### 题目复述

- **任务 A**：定义适用于多种浮点类型的 `golden_ratio<T>`。
- **任务 B**：定义普通类型为 `false`、指针类型为 `true` 的 `is_pointer_value<T>`。
- **验收**：结果可用于 `static_assert`，不使用运行时类型判断。

### 参考实现

```cpp
template<class T>
constexpr T golden_ratio = T(1.6180339887498948482L);

template<class T>
constexpr bool is_pointer_value = false;

template<class T>
constexpr bool is_pointer_value<T*> = true;
```

## 15. 聚合初始化

### 题目复述

- **任务 A**：定义带默认端口和超时的 `ServerConfig`，只显式初始化主机名。
- **任务 B**：定义包含两个 `Point` 和颜色的 `Rectangle`，使用嵌套花括号初始化。
- **验收**：未提供成员取得默认值，类型中没有用户提供的构造函数。

### 参考实现

```cpp
struct ServerConfig {
    std::string host;
    int port = 8080;
    int timeout_seconds = 30;
};

struct Point { int x; int y; };
struct Rectangle {
    Point top_left;
    Point bottom_right;
    std::string color;
};

ServerConfig config{"localhost"};
Rectangle area{{0, 0}, {100, 50}, "blue"};
```

## 16. make_unique

### 题目复述

- **任务 A**：定义多态 `Shape/Circle`，工厂返回 `unique_ptr<Shape>`。
- **任务 B**：使用 `make_unique<int[]>(5)` 创建数组并填入平方数。
- **验收**：基类析构为虚函数，无裸 `new/delete`，数组输出 `0 1 4 9 16`。

### 参考实现

```cpp
struct Shape {
    virtual ~Shape() = default;
    virtual double area() const = 0;
};
struct Circle : Shape {
    explicit Circle(double radius) : radius_(radius) {}
    double area() const override { return 3.1415926 * radius_ * radius_; }
    double radius_;
};

std::unique_ptr<Shape> makeCircle(double radius) {
    return std::make_unique<Circle>(radius);
}

auto values = std::make_unique<int[]>(5);
for (int i = 0; i < 5; ++i) values[i] = i * i;
```

## 17. 字面量

### 题目复述

- **任务 A**：用二进制字面量定义读、写、执行权限位，并组合检查权限。
- **任务 B**：用数字分隔符表达 1 MiB、2.4 GHz 和一个 16 位掩码。
- **验收**：权限检查使用按位运算，加入或去掉分隔符不改变数值。

### 参考实现

```cpp
constexpr unsigned read = 0b001;
constexpr unsigned write = 0b010;
constexpr unsigned execute = 0b100;
constexpr unsigned permissions = read | write;
static_assert((permissions & read) != 0, "");
static_assert((permissions & execute) == 0, "");

constexpr auto one_mib = 1'048'576;
constexpr auto cpu_hz = 2'400'000'000ULL;
constexpr auto mask = 0b1111'0000'1010'0101;
```
