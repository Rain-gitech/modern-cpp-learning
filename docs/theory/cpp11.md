# C++11 理论分析

## 1. 类型推导：auto、decltype 与尾置返回类型

`auto` 的核心价值不是少写几个字符，而是让声明类型跟随表达式真实类型，避免迭代器、模板返回
类型等冗长且脆弱的重复。变量 `auto` 基本遵循模板按值参数推导：默认去掉引用和顶层
`const`；如果需要别名语义，应显式写 `auto&` 或 `const auto&`。`decltype` 不执行表达式，
而是查询类型；未加括号的名字通常取得声明类型，加括号后的左值表达式通常得到 `T&`。

尾置返回类型让返回类型出现在参数列表之后，因此可以引用参数名。C++11 中它对泛型算术和代理
类型尤其重要。工程中不要为了“现代”而滥用推导：公共接口、单位或所有权需要清晰表达时，
显式类型更有价值。

- 参考：[auto](https://en.cppreference.com/w/cpp/language/auto.html)、
  [decltype](https://en.cppreference.com/w/cpp/language/decltype.html)
- 书籍：《Effective Modern C++》Items 1–6。

## 2. 范围 for

范围 for 把“获取 `begin/end`、比较、递增、解引用”这一遍历协议交给语言表达，减少迭代器样板
代码。它不仅适用于标准容器，也适用于数组以及能通过成员或 ADL 找到 `begin/end` 的类型。
关键决策是循环变量：`auto` 复制元素，`auto&` 修改元素，`const auto&` 避免复制并禁止修改。

循环内部改变容器结构可能使迭代器失效，例如向 `vector` 添加元素导致重新分配。另一个边界是
代理引用，例如 `vector<bool>` 的元素并非真正的 `bool&`。因此应根据语义选择循环变量，而不是
机械地总写一种形式。

- 参考：[range-for](https://en.cppreference.com/w/cpp/language/range-for.html)
- 指南：C++ Core Guidelines `ES.71`，优先使用范围 for 表达简单遍历。

## 3. Lambda

Lambda 表达式生成一个匿名闭包类型，对象内部保存捕获状态，并提供函数调用运算符。它把短小
策略放在使用位置，特别适合 STL 算法、回调和局部状态机。按值捕获保存创建时的副本，按引用
捕获只保存别名，不延长对象生命周期。`mutable` 允许修改闭包中的按值副本，不会自动修改外部
变量。

最重要的工程问题是生命周期：同步算法中的引用捕获通常容易判断，但被保存、异步执行或跨线程
传递的闭包可能在原局部变量销毁后才调用。此时应捕获值、智能指针或具有明确生命周期的对象。

- 参考：[Lambda expressions](https://en.cppreference.com/w/cpp/language/lambda.html)
- 书籍：《Effective Modern C++》Items 31–34。

## 4. 智能指针与所有权

智能指针把资源释放绑定到对象生命周期，是 RAII 在动态内存上的标准表达。`unique_ptr` 表示
唯一所有权，尺寸通常与裸指针相近，并支持自定义删除器；`shared_ptr` 通过控制块维护共享引用
计数；`weak_ptr` 观察控制块但不增加强引用，用于缓存和打破循环引用。

选择原则是先画清所有权关系，而不是先选择指针类型。默认使用值对象或 `unique_ptr`；
只有多个对象确实共同决定资源寿命时才使用 `shared_ptr`。裸指针和引用可以继续用于非拥有观察，
但接口应让这一点清晰。

### unique_ptr：接口就是所有权契约

`unique_ptr<T>` 不可复制，只能移动，这使“唯一所有者”成为编译期约束。函数参数的写法直接表达
意图：

- `const T&` 或 `const T*`：只观察，不接管所有权。
- `unique_ptr<T>`：函数消费所有权。
- `unique_ptr<T>&`：函数可以操作指针对象，但不接管所有权。
- 返回 `unique_ptr<T>`：工厂把新资源的所有权交给调用方。

`unique_ptr<T[]>` 使用 `delete[]` 管理动态数组，但现代代码通常优先 `vector<T>`，因为后者同时
保存长度并提供容器接口。数组智能指针主要用于必须与数组分配接口兼容的场景。

### 自定义删除器：智能指针不只管理 new

删除器把“如何释放资源”封装进指针类型，因此 `unique_ptr` 还能管理 `FILE*`、操作系统句柄、
数据库连接和第三方 C API 资源。删除器必须满足析构路径不抛异常。对 `unique_ptr` 而言，
有状态删除器可能影响对象尺寸；对 `shared_ptr` 而言，删除器通常存储在控制块中。

### 多态所有权

`unique_ptr<Base>` 可以拥有 `Derived`，适合异构多态集合。通过基类指针销毁派生对象时，
基类析构函数必须是 `public virtual`，否则行为未定义。若对象并不需要运行时多态，值语义和
`variant` 往往更简单。

### shared_ptr 控制块

`shared_ptr` 通常包含对象指针和控制块指针。控制块保存：

- 强引用计数：归零时销毁对象。
- 弱引用计数：归零时释放控制块。
- 删除器和可能的分配器状态。

复制 `shared_ptr` 是线程安全地修改引用计数，但被管理对象本身并不会因此自动线程安全。
`use_count()` 适合教学和诊断，不应作为同步或业务判断，因为结果观察后可能立即变化。

`make_shared<T>` 通常把对象和控制块放在一次分配中，具有更好的局部性和异常安全；代价是只要还有
`weak_ptr`，合并分配的整块内存可能无法释放，即使对象析构已经发生。直接
`shared_ptr<T>{new T}` 通常需要对象和控制块两次分配，但可使用特殊删除器。

### shared_ptr 别名构造

别名构造函数允许一个 `shared_ptr` 共享另一个对象的控制块，却暴露不同的指针，例如指向对象的
某个成员。它适合“成员视图必须保证整个宿主对象存活”的场景。别名指针的 `get()` 可以不同，
但 `owner_before` 能判断它们是否共享所有权。

### weak_ptr：缓存、观察者与循环引用

`weak_ptr` 不延长对象寿命。使用前调用 `lock()`，成功时得到临时 `shared_ptr`，失败表示对象已经
销毁。这一“先提升所有权再使用”的过程避免检查 `expired()` 后对象立即消失的竞态。

缓存可保存 `weak_ptr`：外界仍使用对象时命中缓存；无人使用时对象自动释放，下次请求重新创建。
双向对象图中，一条边必须是非拥有关系。例如父对象拥有子对象，子对象通常只用 `weak_ptr`
观察父对象，否则两个强引用会形成无法归零的环。

### enable_shared_from_this

成员函数有时需要把“当前对象”交给异步任务或其他组件，并要求共享所有权。直接写
`shared_ptr<T>{this}` 会创建第二个控制块并导致重复删除。继承
`enable_shared_from_this<T>` 后，可以调用 `shared_from_this()` 获得共享原控制块的指针。

前提是对象已经由 `shared_ptr` 管理。对栈对象或尚未建立共享所有权的对象调用
`shared_from_this()` 会抛出 `bad_weak_ptr`。常见做法是使用静态工厂并限制构造函数访问。

### 必须避免的错误模式

```cpp
Widget* raw = new Widget;
std::shared_ptr<Widget> first(raw);
std::shared_ptr<Widget> second(raw); // 错误：两个控制块会重复 delete
```

应从第一个 `shared_ptr` 复制得到其他所有者，或者一开始使用 `make_shared`。同样，不要从
`unique_ptr.get()` 构造 `shared_ptr`；需要转换所有权时，应移动整个 `unique_ptr`。

- 参考：[unique_ptr](https://en.cppreference.com/w/cpp/memory/unique_ptr.html)、
  [shared_ptr](https://en.cppreference.com/w/cpp/memory/shared_ptr.html)、
  [weak_ptr](https://en.cppreference.com/w/cpp/memory/weak_ptr.html)、
  [enable_shared_from_this](https://en.cppreference.com/w/cpp/memory/enable_shared_from_this.html)
- 指南：C++ Core Guidelines `R.20–R.24`。
- 书籍：《Effective Modern C++》Items 18–22。

## 5. 右值引用与移动语义

移动语义允许对象把昂贵资源转移给新对象，而不是复制资源内容。`T&&` 可以绑定右值，
移动构造和移动赋值通常窃取句柄，再把源对象置于“有效但值未指定”的状态。`std::move`
只是显式转换为右值表达式；真正的资源转移发生在被调用的移动操作中。

移动构造常声明 `noexcept`，因为容器扩容需要在失败时维持强异常保证；若移动可能抛异常，
`vector` 可能退回复制。移动后的对象可以析构、重新赋值或调用明确允许的操作，但不应假设它
保留旧值。

- 参考：[move constructor](https://en.cppreference.com/w/cpp/language/move_constructor.html)、
  [std::move](https://en.cppreference.com/w/cpp/utility/move.html)
- 书籍：《Effective Modern C++》Items 23、25、29。

## 6. 完美转发与可变参数模板

可变参数模板让模板接受任意数量和类型的参数。转发引用是参与类型推导的 `T&&`：传入左值时
`T` 推导为左值引用，传入右值时推导为非引用类型；引用折叠规则最终形成正确参数类型。
`std::forward<T>` 根据推导结果有条件地恢复原始值类别。

完美转发适合构造工厂、包装器和 `emplace` 接口，但会增加重载解析和错误信息复杂度。
不要把所有接口都写成万能引用；当参数类型集合明确或需要验证时，普通值参数和明确重载通常
更清晰。

- 参考：[reference initialization](https://en.cppreference.com/w/cpp/language/reference_initialization.html)、
  [std::forward](https://en.cppreference.com/w/cpp/utility/forward.html)、
  [parameter packs](https://en.cppreference.com/w/cpp/language/parameter_pack.html)
- 书籍：《Effective Modern C++》Items 24–30。

## 7. constexpr 与用户定义字面量

`constexpr` 表示对象或函数具备参与常量表达式求值的能力。它不是“强制编译期执行”：
同一个 `constexpr` 函数可以因调用上下文不同而在编译期或运行期执行。C++11 对函数体限制较严，
后续标准逐步放宽。常量表达式可用于数组边界、模板参数、`static_assert` 和静态初始化。

用户定义字面量为领域单位提供类型化语法，例如距离、时间或容量。但应避免为常见运算发明晦涩
后缀；字面量最好返回强类型，而不是只返回裸整数。

- 参考：[constexpr](https://en.cppreference.com/w/cpp/language/constexpr.html)、
  [user-defined literals](https://en.cppreference.com/w/cpp/language/user_literal.html)
- 书籍：《Effective Modern C++》Item 15。

## 8. 委托构造与继承构造

委托构造允许一个构造函数调用同类另一个构造函数，集中维护不变量和默认参数。目标构造函数先
完成全部成员初始化，然后执行委托者函数体。委托构造函数不能同时再初始化其他成员，因为对象
初始化责任已经交给目标构造函数。

`using Base::Base` 可以把基类构造接口引入派生类，减少机械转发。但这也会扩大派生类公开接口；
如果派生类有额外不变量，并非所有基类构造方式都合法，就应显式编写构造函数。

- 参考：[delegating constructor](https://en.cppreference.com/w/cpp/language/initializer_list.html#Delegating_constructor)、
  [using declaration](https://en.cppreference.com/w/cpp/language/using_declaration.html)
- 书籍：《C++ Primer》第 7 章“类”、第 15 章“面向对象程序设计”。

## 9. enum class

传统无作用域枚举会把枚举项注入外围作用域，并可隐式转换为整数。`enum class` 把枚举项限制在
枚举类型作用域中，不允许隐式跨类型转换，因此适合状态、模式和协议字段。指定底层类型可控制
对象尺寸和 ABI，但序列化时仍应明确协议版本和字节序。

强类型并不意味着自动支持位运算。若枚举表示标志集合，应提供受控运算符或包装类型，而不是
到处 `static_cast`。

- 参考：[enumeration declaration](https://en.cppreference.com/w/cpp/language/enum.html)
- 指南：C++ Core Guidelines `Enum.3`，优先使用有作用域枚举。

## 10. nullptr 与 static_assert

`nullptr` 的类型是 `std::nullptr_t`，它能转换为任意指针类型，但不会像整数常量 `0/NULL`
那样参与整数重载，因此消除了大量空指针重载歧义。现代 C++ 中应统一使用 `nullptr`。

`static_assert` 在编译期检查条件，适合表达模板要求、对象布局假设和常量算法结果。它不能替代
运行时输入验证；判断标准是条件是否完全由编译期信息决定。

- 参考：[nullptr](https://en.cppreference.com/w/cpp/language/nullptr.html)、
  [static_assert](https://en.cppreference.com/w/cpp/language/static_assert.html)
- 书籍：《Effective Modern C++》Item 8。
