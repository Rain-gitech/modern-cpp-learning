# C++11、14、17 新特性学习计划

## 概述
这是一个系统性学习C++11、C++14、C++17新特性的学习计划，包含理论学习和实践代码示例。

---

## 第一阶段：C++11 新特性（核心基础）

### 1.1 类型推导（auto 和 decltype）
- **学习内容**：
  - `auto` 关键字的使用场景和限制
  - `decltype` 的工作原理
  - 尾随返回类型
- **实践代码**：`src/cpp11/01_type_deduction.cpp`

### 1.2 范围for循环（Range-based for loop）
- **学习内容**：
  - 简化的容器遍历语法
  - 与STL容器的配合使用
- **实践代码**：`src/cpp11/02_range_for.cpp`

### 1.3 Lambda表达式
- **学习内容**：
  - Lambda的语法和结构
  - 捕获列表（值捕获、引用捕获、隐式捕获）
  - 可变Lambda
- **实践代码**：`src/cpp11/03_lambda.cpp`

### 1.4 智能指针（unique_ptr、shared_ptr、weak_ptr）
- **学习内容**：
  - RAII原则和智能指针的设计理念
  - `unique_ptr` 的独占所有权
  - `shared_ptr` 的共享所有权和引用计数
  - `weak_ptr` 解决循环引用问题
- **实践代码**：`src/cpp11/04_smart_pointers.cpp`

### 1.5 右值引用和移动语义
- **学习内容**：
  - 左值与右值的区别
  - 右值引用（&&）
  - `std::move` 的作用
  - 移动构造函数和移动赋值运算符
- **实践代码**：`src/cpp11/05_rvalue_move.cpp`

### 1.6 完美转发和可变参数模板
- **学习内容**：
  - `std::forward` 完美转发
  - 可变参数模板（variadic templates）
  - 模板参数包展开
- **实践代码**：`src/cpp11/06_perfect_forward.cpp`

### 1.7 constexpr 和 字面量
- **学习内容**：
  - 编译期常量表达式
  - constexpr函数
  - 用户定义字面量
- **实践代码**：`src/cpp11/07_constexpr.cpp`

### 1.8 委托构造函数和继承构造函数
- **学习内容**：
  - 委托构造函数减少代码重复
  - 继承构造函数简化派生类构造
- **实践代码**：`src/cpp11/08_constructors.cpp`

### 1.9 强类型枚举（enum class）
- **学习内容**：
  - enum vs enum class
  - 类型安全和作用域
- **实践代码**：`src/cpp11/09_enum_class.cpp`

### 1.10 nullptr 和 静态断言
- **学习内容**：
  - nullptr 取代 NULL
  - static_assert 编译期断言
- **实践代码**：`src/cpp11/10_nullptr_static_assert.cpp`

---

## 第二阶段：C++14 新特性（改进与增强）

### 2.1 泛型Lambda
- **学习内容**：
  - Lambda中的auto参数
  - 与模板函数的对比
- **实践代码**：`src/cpp14/01_generic_lambda.cpp`

### 2.2 Lambda捕获表达式
- **学习内容**：
  - 初始化捕获（init capture）
  - 移动捕获
- **实践代码**：`src/cpp14/02_lambda_capture.cpp`

### 2.3 返回类型推导
- **学习内容**：
  - 函数返回类型自动推导
  - decltype(auto)
- **实践代码**：`src/cpp14/03_return_type_deduction.cpp`

### 2.4 变量模板
- **学习内容**：
  - 变量模板的定义和使用
  - 与类模板静态成员的对比
- **实践代码**：`src/cpp14/04_variable_templates.cpp`

### 2.5 聚合体初始化增强
- **学习内容**：
  - 聚合体的定义
  - 聚合体初始化的简化
- **实践代码**：`src/cpp14/05_aggregate_init.cpp`

### 2.6 std::make_unique
- **学习内容**：
  - make_unique的实现和使用
  - 与make_shared的一致性
- **实践代码**：`src/cpp14/06_make_unique.cpp`

### 2.7 二进制字面量和数字分隔符
- **学习内容**：
  - 0b前缀的二进制字面量
  - '作为数字分隔符
- **实践代码**：`src/cpp14/07_binary_literals.cpp`

---

## 第三阶段：C++17 新特性（现代化工具）

### 3.1 结构化绑定（Structured Bindings）
- **学习内容**：
  - 解包tuple、pair和结构体
  - 与auto的配合使用
- **实践代码**：`src/cpp17/01_structured_bindings.cpp`

### 3.2 if constexpr 和 constexpr if
- **学习内容**：
  - 编译期条件分支
  - 模板元编程的简化
- **实践代码**：`src/cpp17/02_if_constexpr.cpp`

### 3.3 折叠表达式（Fold Expressions）
- **学习内容**：
  - 一元和二元折叠
  - 简化可变参数模板的编写
- **实践代码**：`src/cpp17/03_fold_expressions.cpp`

### 3.4 类模板参数推导（CTAD）
- **学习内容**：
  - 自动推导类模板参数
  - 推导指南（deduction guides）
- **实践代码**：`src/cpp17/04_ctad.cpp`

### 3.5 inline 变量
- **学习内容**：
  - 头文件中定义全局变量
  - 避免ODR违规
- **实践代码**：`src/cpp17/05_inline_variables.cpp`

### 3.6 std::optional、std::variant、std::any
- **学习内容**：
  - optional表示可能存在的值
  - variant类型安全的联合体
  - any类型擦除的容器
- **实践代码**：`src/cpp17/06_optional_variant_any.cpp`

### 3.7 std::filesystem
- **学习内容**：
  - 文件系统操作API
  - 路径、目录、文件操作
- **实践代码**：`src/cpp17/07_filesystem.cpp`

### 3.8 并行算法库
- **学习内容**：
  - 执行策略（execution policies）
  - 并行版本的STL算法
- **实践代码**：`src/cpp17/08_parallel_algorithms.cpp`

---

## 学习路径建议

### 周计划（共6周）
- **第1-2周**：深入学习C++11核心特性，完成所有C++11示例代码
- **第3周**：学习C++14新特性，完成所有C++14示例代码
- **第4-5周**：学习C++17新特性，完成所有C++17示例代码
- **第6周**：综合实践项目，将所学特性应用到实际项目中

### 学习方法
1. 先阅读理论，理解概念
2. 运行和阅读示例代码
3. 尝试修改和扩展示例
4. 思考如何在自己的项目中应用

---

## 项目结构
```
ModernCpp/
├── src/
│   ├── cpp11/          # C++11 特性示例
│   ├── cpp14/          # C++14 特性示例
│   └── cpp17/          # C++17 特性示例
├── CMakeLists.txt      # 构建配置
└── .trae/
    └── documents/      # 学习计划文档
```
