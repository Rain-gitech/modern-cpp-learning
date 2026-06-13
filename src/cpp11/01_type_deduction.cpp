/*
理论摘要：
- auto 按类似模板参数推导的规则从初始化表达式得到类型，默认去掉引用和顶层 const。
- decltype 查询表达式类型而不执行表达式；额外括号可能使结果从 T 变为 T&。
- 尾置返回类型允许返回类型引用参数名，是 C++11 泛型函数的重要工具。
- 推导能减少重复，但公共接口、单位和所有权语义仍应优先清晰。
- 常见陷阱：auto value 会复制；需要别名时显式使用 auto& 或 const auto&。
详细理论：docs/theory/cpp11.md - 1. 类型推导
*/
#include <iostream>
#include <vector>
#include <typeinfo>

using namespace std;

int add(int a, int b) { return a + b; }

auto trailingReturn(int a, int b) -> decltype(a + b) {
    return a + b;
}


int main() {
    cout << "=== C++11: Type Deduction (auto and decltype) ===" << endl;

    auto x = 42;
    auto y = 3.14;
    auto str = "Hello, C++11!";
    cout << "auto x = 42; type: " << typeid(x).name() << ", value: " << x << endl;
    cout << "auto y = 3.14; type: " << typeid(y).name() << ", value: " << y << endl;
    cout << "auto str = \"Hello\"; type: " << typeid(str).name() << endl;

    vector<int> vec = {1, 2, 3, 4, 5};
    auto it = vec.begin();
    
    cout << "Vector via auto iterator: ";
    for (; it != vec.end(); ++it) {
        cout << *it << " ";
    }
    cout << endl;

    decltype(x) z = 100;
    cout << "decltype(x) z = 100; type same as x: " << z << endl;

    decltype(add(1, 2)) result = add(5, 6);
    cout << "decltype(add(1,2)) result = 11; value: " << result << endl;

    auto tr = trailingReturn(10, 20);
    cout << "Trailing return type function: " << tr << endl;

    return 0;
}

/*
==================== 练习题 ====================
任务 A：补全 auto、const auto& 和 auto& 声明，使类型断言通过，并通过引用修改原变量。
任务 B：实现尾置返回类型的泛型 add(T, U)，使 add(1, 2.5) 推导为 double。
验收条件：按 C++11 编译，程序退出码为 0，并能解释 auto 为什么去掉顶层 const。
参考答案：docs/solutions/cpp11.md - 1. 类型推导
*/
