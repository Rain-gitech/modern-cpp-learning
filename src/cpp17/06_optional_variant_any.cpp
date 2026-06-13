/*
理论摘要：
- optional<T> 表示一个已知类型的值可能不存在。
- variant<Ts...> 表示值属于一个封闭类型集合；any 保存运行时开放类型。
- 静态信息越多，编译器越能检查完整性，因此优先 optional 和 variant。
- visit 可把 variant 分派集中处理；any_cast 的类型错误只能在运行时发现。
- 常见陷阱：用这些工具掩盖本应明确的数据模型，会降低接口可读性。
详细理论：docs/theory/cpp17.md - 23. optional、variant 与 any
*/
#include <iostream>
#include <optional>
#include <variant>
#include <any>
#include <string>
#include <vector>

using namespace std;

optional<int> divide(int a, int b) {
    if (b == 0) return nullopt;
    return a / b;
}


optional<string> findUser(int id) {
    if (id == 1) return "Alice";
    if (id == 2) return "Bob";
    return nullopt;
}

using Number = variant<int, double, string>;

void printNumber(const Number& num) {
    if (holds_alternative<int>(num)) {
        cout << "Integer: " << get<int>(num) << endl;
    } else if (holds_alternative<double>(num)) {
        cout << "Double: " << get<double>(num) << endl;
    } else if (holds_alternative<string>(num)) {
        cout << "String: " << get<string>(num) << endl;
    }
}

struct NumberVisitor {
    void operator()(int i) const { cout << "Visited int: " << i << endl; }
    void operator()(double d) const { cout << "Visited double: " << d << endl; }
    void operator()(const string& s) const { cout << "Visited string: " << s << endl; }
};

void processAny(const any& a) {
    if (a.type() == typeid(int)) {
        cout << "Any holds int: " << any_cast<int>(a) << endl;
    } else if (a.type() == typeid(double)) {
        cout << "Any holds double: " << any_cast<double>(a) << endl;
    } else if (a.type() == typeid(string)) {
        cout << "Any holds string: " << any_cast<string>(a) << endl;
    } else {
        cout << "Any holds unknown type" << endl;
    }
}

int main() {
    cout << "=== C++17: std::optional, std::variant, std::any ===" << endl;

    cout << "\n--- std::optional ---" << endl;
    auto result1 = divide(10, 2);
    if (result1) {
        cout << "10 / 2 = " << *result1 << endl;
    }

    auto result2 = divide(10, 0);
    if (!result2) {
        cout << "10 / 0: Division by zero" << endl;
    }

    cout << "Using value_or: " << result2.value_or(-1) << endl;

    auto user1 = findUser(1);
    cout << "User 1: " << user1.value_or("Not found") << endl;
    auto user3 = findUser(3);
    cout << "User 3: " << user3.value_or("Not found") << endl;

    cout << "\n--- std::variant ---" << endl;
    Number num1 = 42;
    Number num2 = 3.14;
    Number num3 = string("Hello");

    printNumber(num1);
    printNumber(num2);
    printNumber(num3);

    cout << "Index of num1: " << num1.index() << endl;
    cout << "Index of num2: " << num2.index() << endl;

    cout << "\n--- Visiting variant ---" << endl;
    visit(NumberVisitor{}, num1);
    visit(NumberVisitor{}, num2);
    visit(NumberVisitor{}, num3);

    cout << "\n--- Modifying variant ---" << endl;
    Number num = 100;
    printNumber(num);
    num = 200.5;
    printNumber(num);
    num = string("Changed");
    printNumber(num);

    cout << "\n--- std::any ---" << endl;
    any a1 = 42;
    any a2 = 3.14;
    any a3 = string("Hello from any");

    processAny(a1);
    processAny(a2);
    processAny(a3);

    cout << "\n--- Storing any in container ---" << endl;
    vector<any> anyList;
    anyList.push_back(10);
    anyList.push_back(20.5);
    anyList.push_back(string("apple"));

    cout << "anyList contents:" << endl;
    for (const auto& item : anyList) {
        processAny(item);
    }

    cout << "\n--- Modifying any ---" << endl;
    any a = 100;
    processAny(a);
    a = string("Now a string");
    processAny(a);
    a.reset();
    if (!a.has_value()) {
        cout << "Any has no value after reset" << endl;
    }

    cout << "\n--- Comparison ---" << endl;
    cout << "std::optional: May or may not hold a value of one type" << endl;
    cout << "std::variant: Holds one of several specified types" << endl;
    cout << "std::any: Holds a value of any type (type erasure)" << endl;

    cout << "\n--- When to Use ---" << endl;
    cout << "optional: Functions that may fail to return a value" << endl;
    cout << "variant: Type-safe union, known set of types" << endl;
    cout << "any: Dynamic type, heterogeneous containers" << endl;

    cout << "\n--- Type Safety ---" << endl;
    cout << "optional and variant are type-safe at compile time" << endl;
    cout << "any requires runtime type checking" << endl;

    return 0;
}

/*
==================== 练习题 ====================
任务 A：实现 optional<int> parseInt(string_view)，非法输入或越界时返回 nullopt。
任务 B：使用 variant<Circle, Rectangle> 表示形状，并通过 visit 计算面积。
思考题：类型集合由运行时插件决定时，为什么 any 可能比 variant 合适？
验收条件：不使用失败哨兵值，访问器覆盖 variant 中全部类型。
参考答案：docs/solutions/cpp17.md - 23. optional、variant、any
*/
