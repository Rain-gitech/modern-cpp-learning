/*
理论摘要：
- C++14 允许普通函数从 return 语句推导 auto 返回类型。
- 多个可达 return 必须推导出相容的同一类型，递归函数通常需显式返回类型。
- decltype(auto) 使用 decltype 规则，可精确保留引用和值类别。
- 它适合转发包装器，但公共接口中可能降低可读性并放大生命周期错误。
- 常见陷阱：return (local) 可能推导出局部对象引用并产生悬空。
详细理论：docs/theory/cpp14.md - 13. 函数返回类型推导与 decltype(auto)
*/
#include <iostream>
#include <string>
#include <typeinfo>
#include <utility>
#include <vector>

using namespace std;

auto add(int a, int b) {
    return a + b;
}


auto getGreeting(const string& name) {
    return "Hello, " + name + "!";
}

auto createVector() {
    return vector<int>{1, 2, 3, 4, 5};
}

auto& getReference(int& x) {
    return x;
}

decltype(auto) getValue(int x) {
    return x;
}

decltype(auto) getRef(int& x) {
    return x;
}

int&& forwardRef(int&& x) {
    return forward<int>(x);
}

int factorial(int n) {
    if (n <= 1) return 1;
    return n * factorial(n - 1);
}

template<typename T, typename U>
auto multiply(T a, U b) {
    return a * b;
}

auto choose(bool flag) {
    if (flag) return string("Hello");
    return string("World");
}

int main() {
    cout << "=== C++14: Return Type Deduction ===" << endl;

    cout << "\n--- Basic Return Type Deduction ---" << endl;
    auto sum = add(5, 3);
    cout << "add(5, 3) = " << sum << ", type: " << typeid(sum).name() << endl;

    auto greeting = getGreeting("Alice");
    cout << "getGreeting: " << greeting << endl;

    auto vec = createVector();
    cout << "createVector size: " << vec.size() << endl;

    cout << "\n--- Reference Return ---" << endl;
    int x = 42;
    auto& ref = getReference(x);
    ref = 100;
    cout << "x after modifying ref: " << x << endl;

    cout << "\n--- decltype(auto) ---" << endl;
    int val = 42;
    auto v = getValue(val);
    cout << "getValue returns value: " << v << endl;

    auto& r = getRef(val);
    r = 200;
    cout << "getRef returns reference, val: " << val << endl;

    int source = 300;
    int&& rr = forwardRef(move(source));
    cout << "forwardRef returns rvalue reference: " << rr << endl;

    cout << "\n--- Recursive Function ---" << endl;
    cout << "factorial(5) = " << factorial(5) << endl;

    cout << "\n--- Function Template ---" << endl;
    auto result1 = multiply(5, 3);
    cout << "multiply(5, 3) = " << result1 << ", type: " << typeid(result1).name() << endl;

    auto result2 = multiply(2.5, 4.0);
    cout << "multiply(2.5, 4.0) = " << result2 << ", type: " << typeid(result2).name() << endl;

    cout << "\n--- Multiple Return Paths ---" << endl;
    cout << "choose(true): " << choose(true) << endl;
    cout << "choose(false): " << choose(false) << endl;

    cout << "\n--- Compilation Error Examples ---" << endl;
    cout << "These would cause compilation errors:" << endl;
    cout << "// auto inconsistent(bool flag) { if (flag) return 42; return \"hello\"; }" << endl;
    cout << "// auto forwardDeclare();  // Need definition before use" << endl;

    return 0;
}

/*
==================== 练习题 ====================
任务 A：分别实现返回副本的 frontValue 和返回可修改引用的 frontReference。
任务 B：通过 Holder::value 比较 return h.value 与 return (h.value) 的推导结果。
验收条件：引用返回值可以修改容器，并用 static_assert 验证值返回与引用返回类型。
参考答案：docs/solutions/cpp14.md - 13. 返回类型推导
*/
