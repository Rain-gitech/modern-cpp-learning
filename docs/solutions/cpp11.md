# C++11 练习参考答案

以下代码展示关键实现。每段可放入独立程序验证。

## 1. 类型推导

### 题目复述

- **任务 A**：补全 `auto`、`const auto&` 和 `auto&` 声明，使类型断言通过，并通过引用修改原变量。
- **任务 B**：实现尾置返回类型的泛型 `add(T, U)`，使 `add(1, 2.5)` 推导为 `double`。
- **验收**：按 C++11 编译，程序退出码为 0，并能解释 `auto` 为什么去掉顶层 `const`。

### 参考实现

```cpp
const int source = 42;
auto copy = source;
const auto& view = source;
int value = 10;
auto& reference = value;

template<class T, class U>
auto add(T left, U right) -> decltype(left + right) {
    return left + right;
}
```

`copy` 是新对象，因此顶层 `const` 被去掉；两个引用声明显式保留引用语义。

## 2. 范围 for

### 题目复述

- **任务 A**：使用范围 for 和 `std::toupper`，将 `{"modern", "cpp"}` 原地转换为大写。
- **任务 B**：定义可统计复制次数的 `Tracked`，比较按值与 `const auto&` 遍历产生的复制次数。
- **验收**：输出包含 `MODERN CPP`，引用遍历不复制元素。

### 参考实现

```cpp
for (auto& word : words) {
    for (auto& ch : word) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
}

for (const auto& item : tracked_items) {
    (void)item;
}
```

按值写成 `for (auto item : tracked_items)` 会为每个元素调用复制构造。

## 3. Lambda

### 题目复述

- **任务 A**：使用 Lambda 将字符串按长度升序排序，长度相同时按字典序排序。
- **任务 B**：实现不使用全局变量的 `makeCounter(int start)`，每次调用返回递增值。
- **验收**：排序结果为 `a cc bbb`，从 10 开始依次返回 11、12、13。

### 参考实现

```cpp
std::sort(words.begin(), words.end(),
          [](const std::string& left, const std::string& right) {
              return left.size() != right.size()
                         ? left.size() < right.size()
                         : left < right;
          });

std::function<int()> makeCounter(int start) {
    return [start]() mutable { return ++start; };
}
```

## 4. 智能指针

### 题目复述

- **任务 A**：设计观察、消费和返回 `unique_ptr` 的所有权接口。
- **任务 B**：使用自定义删除器管理 `FILE*`。
- **任务 C**：建立 `vector<unique_ptr<Base>>` 多态集合。
- **任务 D**：使用 `shared_ptr` 别名构造函数创建成员视图。
- **任务 E**：使用 `weak_ptr` 实现可过期缓存。
- **任务 F**：使用 `weak_ptr` 打破父子双向关系的循环引用。
- **任务 G**：使用 `enable_shared_from_this` 安全共享当前对象。
- **验收**：所有对象正常析构，缓存可重建，控制块关系正确，无重复释放。

### 参考实现

```cpp
std::unique_ptr<Resource> makeResource(int id) {
    return std::unique_ptr<Resource>{new Resource{id}};
}

void observe(const Resource* resource) {
    if (resource) resource->use();
}

void consume(std::unique_ptr<Resource> resource) {
    resource->use();
}

struct FileCloser {
    void operator()(FILE* file) const noexcept {
        if (file) std::fclose(file);
    }
};

struct Shape {
    virtual ~Shape() = default;
    virtual const char* name() const = 0;
};

struct Document {
    std::string content;
};

auto document = std::make_shared<Document>();
std::shared_ptr<std::string> view{document, &document->content};

class Cache {
public:
    std::shared_ptr<Resource> get(const std::string& key) {
        if (auto existing = entries_[key].lock()) return existing;
        auto created = std::make_shared<Resource>(next_id_++);
        entries_[key] = created;
        return created;
    }
private:
    int next_id_{1};
    std::map<std::string, std::weak_ptr<Resource>> entries_;
};

struct Child;
struct Parent {
    std::shared_ptr<Child> child;
};
struct Child {
    std::weak_ptr<Parent> parent;
};

class Session : public std::enable_shared_from_this<Session> {
public:
    static std::shared_ptr<Session> create() {
        return std::shared_ptr<Session>{new Session};
    }
    std::shared_ptr<Session> handle() {
        return shared_from_this();
    }
private:
    Session() = default;
};
```

C++11 尚无 `make_unique`，因此工厂内部需要一次受控的 `new`。不要从同一裸指针构造两个
`shared_ptr`，也不要在对象尚未被 `shared_ptr` 管理时调用 `shared_from_this()`。

## 5. 移动语义

### 题目复述

- **任务 A**：为动态数组 `Buffer` 实现 Rule of Five，复制为深拷贝，移动后源对象大小为 0。
- **任务 B**：观察 `vector` 扩容时复制与移动的选择，并比较移动构造有无 `noexcept` 的结果。
- **验收**：复制对象互不影响，移动不重新分配数组，程序无资源泄漏。

### 参考实现

```cpp
Buffer(Buffer&& other) noexcept
    : data_(other.data_), size_(other.size_) {
    other.data_ = nullptr;
    other.size_ = 0;
}

Buffer& operator=(Buffer&& other) noexcept {
    if (this != &other) {
        delete[] data_;
        data_ = other.data_;
        size_ = other.size_;
        other.data_ = nullptr;
        other.size_ = 0;
    }
    return *this;
}
```

复制操作应先分配新数组并复制，再替换旧资源；移动标记 `noexcept` 后容器扩容可优先移动。

## 6. 完美转发

### 题目复述

- **任务 A**：实现简化版 `makeUnique<T>(Args&&...)`，使用 `std::forward` 构造目标对象。
- **任务 B**：实现 `append(vector<T>&, Args&&...)`，将参数原样转发给 `emplace_back`。
- **验收**：左值和右值的值类别均被保留，没有不必要复制。

### 参考实现

```cpp
template<class T, class... Args>
std::unique_ptr<T> makeUnique(Args&&... args) {
    return std::unique_ptr<T>{new T(std::forward<Args>(args)...)};
}

template<class T, class... Args>
void append(std::vector<T>& values, Args&&... args) {
    values.emplace_back(std::forward<Args>(args)...);
}
```

## 7. constexpr 与字面量

### 题目复述

- **任务 A**：使用 C++11 合法的递归 `constexpr` 实现最大公约数。
- **任务 B**：定义 `_MiB` 用户字面量，使 `4_MiB` 表示四兆字节。
- **验收**：`gcd(48,18)==6` 和容量字面量都能通过 `static_assert`。

### 参考实现

```cpp
constexpr int gcd(int left, int right) {
    return right == 0 ? left : gcd(right, left % right);
}

constexpr unsigned long long operator"" _MiB(unsigned long long value) {
    return value * 1024ULL * 1024ULL;
}
```

## 8. 构造函数

### 题目复述

- **任务 A**：使用委托构造集中 `Connection` 的初始化，默认主机为 `localhost`、端口为 80。
- **任务 B**：让 `AdminUser` 继承 `User(string,int)` 的构造函数，同时保留默认构造。
- **验收**：所有构造路径完整初始化，没有重复赋值逻辑。

### 参考实现

```cpp
class Connection {
public:
    Connection() : Connection("localhost") {}
    explicit Connection(std::string host) : Connection(std::move(host), 80) {}
    Connection(std::string host, int port)
        : host_(std::move(host)), port_(port) {}
private:
    std::string host_;
    int port_;
};

class AdminUser : public User {
public:
    AdminUser() : User("admin", 0) {}
    using User::User;
};
```

## 9. enum class

### 题目复述

- **任务 A**：定义底层类型为 `std::uint8_t` 的 `Status` 强类型枚举。
- **任务 B**：实现 C++11 兼容的泛型 `toUnderlying(E)`。
- **验收**：`Status` 不可隐式转换为整数，`Status::error` 的底层值为 2。

### 参考实现

```cpp
enum class Status : std::uint8_t { ok = 0, busy = 1, error = 2 };

template<class E>
constexpr typename std::underlying_type<E>::type toUnderlying(E value) noexcept {
    return static_cast<typename std::underlying_type<E>::type>(value);
}
```

## 10. nullptr 与 static_assert

### 题目复述

- **任务 A**：定义整数与指针重载，比较传入 `0` 和 `nullptr` 时的重载选择。
- **任务 B**：定义 `FixedBuffer<T,N>`，在编译期要求 `N>0` 且 `sizeof(T)>=4`。
- **验收**：输出分别为 `int` 和 `pointer`；实例化 `FixedBuffer<char,0>` 时编译失败。

### 参考实现

```cpp
void select(int) { std::cout << "int\n"; }
void select(const char*) { std::cout << "pointer\n"; }

template<class T, std::size_t N>
struct FixedBuffer {
    static_assert(N > 0, "buffer size must be positive");
    static_assert(sizeof(T) >= 4, "element type must be at least 4 bytes");
    T data[N];
};
```
